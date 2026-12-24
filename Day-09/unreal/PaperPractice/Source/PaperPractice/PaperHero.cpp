#include "PaperHero.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Engine/Engine.h"
#include "Engine/OverlapResult.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "HealthComponent.h"
#include "InputActionValue.h"
#include "Net/UnrealNetwork.h"
#include "PaperEnemy.h"
#include "PaperGameMode.h"
#include "PaperHUD.h"
#include "PaperPlayerController.h"
#include "PaperFlipbook.h"
#include "PaperFlipbookComponent.h"
#include "PaperPractice.h"
#include "TimerManager.h"

APaperHero::APaperHero()
{
    PrimaryActorTick.bCanEverTick = true;

    bReplicates = true;
    SetReplicateMovement(true);
    SetNetCullDistanceSquared(FMath::Square(CharacterCullDistance));

    GetCapsuleComponent()->InitCapsuleSize(30.f, 60.f);

    UCharacterMovementComponent* Move = GetCharacterMovement();
    Move->bConstrainToPlane = true;
    Move->SetPlaneConstraintNormal(FVector(0.f, 1.f, 0.f));
    Move->MaxWalkSpeed = 600.f;
    Move->JumpZVelocity = 900.f;
    Move->AirControl = 0.6f;
    Move->GravityScale = 1.75f;

    bUseControllerRotationYaw = false;

    GetCapsuleComponent()->SetGenerateOverlapEvents(true);

    Flipbook = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Flipbook"));
    Flipbook->SetupAttachment(RootComponent);
    Flipbook->SetRelativeLocation(FVector(0.f, 0.f, -60.f)); // пивот Bottom Center
    Flipbook->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Flipbook->SetCastShadow(false);

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 1000.f;
    CameraBoom->bDoCollisionTest = false;
    CameraBoom->bUsePawnControlRotation = false;
    CameraBoom->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));

    SideViewCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("SideViewCamera"));
    SideViewCamera->SetupAttachment(CameraBoom);
    SideViewCamera->ProjectionMode = ECameraProjectionMode::Orthographic;
    SideViewCamera->OrthoWidth = 2048.f;
    SideViewCamera->bUsePawnControlRotation = false;

    HealthComp = CreateDefaultSubobject<UHealthComponent>(TEXT("Health"));
}

void APaperHero::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(APaperHero, Health);
    DOREPLIFETIME(APaperHero, KitCount);
    DOREPLIFETIME(APaperHero, Coins);
}

void APaperHero::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);

    if (Flipbook && Anims.Idle)
    {
        Flipbook->SetFlipbook(Anims.Idle);
        CurrentFlipbook = Anims.Idle;
    }
}

void APaperHero::BeginPlay()
{
    Super::BeginPlay();

    SetNetCullDistanceSquared(FMath::Square(CharacterCullDistance));

    if (HealthComp)
    {
        HealthComp->OnHealthChanged.AddDynamic(this, &APaperHero::HandleHealthChanged);
        HealthComp->OnDied.AddDynamic(this, &APaperHero::HandleDied);
    }

    ApplyDefaultMappingContext();
    PlayFlipbook(Anims.Idle, true);
    SyncHealthComponent();
    ApplyHealthVisuals();
    BindToHUD();

    UE_LOG(LogPaperNet, Log, TEXT("BeginPlay %s Health=%d Kits=%d Role=%d Cull=%.0f"),
        *GetName(), Health, KitCount, static_cast<int32>(GetLocalRole()), CharacterCullDistance);
}

void APaperHero::PossessedBy(AController* NewController)
{
    Super::PossessedBy(NewController);
    ApplyDefaultMappingContext();
    BindToHUD();
}

void APaperHero::OnRep_Controller()
{
    Super::OnRep_Controller();
    ApplyDefaultMappingContext();
    BindToHUD();
}

void APaperHero::ApplyDefaultMappingContext()
{
    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
            ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
        {
            Subsystem->AddMappingContext(DefaultContext, 0);
        }
    }
}

void APaperHero::BindToHUD()
{
    if (APaperPlayerController* PC = Cast<APaperPlayerController>(GetController()))
    {
        PC->TryBindHero(this);
    }
}

void APaperHero::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        Input->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APaperHero::Move);
        Input->BindAction(JumpAction, ETriggerEvent::Started, this, &APaperHero::StartJump);
        Input->BindAction(JumpAction, ETriggerEvent::Completed, this, &APaperHero::StopJump);
        Input->BindAction(AttackAction, ETriggerEvent::Started, this, &APaperHero::Attack);
    }

    PlayerInputComponent->BindKey(EKeys::E, IE_Pressed, this, &APaperHero::RequestMedkit);
    PlayerInputComponent->BindKey(EKeys::R, IE_Pressed, this, &APaperHero::RequestInvalidItem);
}

void APaperHero::Move(const FInputActionValue& Value)
{
    if (bIsDead)
    {
        return;
    }

    const FVector2D Axis = Value.Get<FVector2D>();
    if (FMath::IsNearlyZero(Axis.X))
    {
        return;
    }

    AddMovementInput(FVector::ForwardVector, Axis.X);
    UpdateFacing(Axis.X);
}

void APaperHero::StartJump()
{
    if (bIsDead || !CanJump())
    {
        return;
    }

    Jump();
}

void APaperHero::StopJump()
{
    StopJumping();
}

void APaperHero::Attack()
{
    ServerAttack();
}

void APaperHero::ServerAttack_Implementation()
{
    if (!HasAuthority())
    {
        return;
    }

    PerformAttack();
}

void APaperHero::PerformAttack()
{
    if (bIsDead || bIsAttacking || CooldownLeft > 0.f)
    {
        return;
    }

    bIsAttacking = true;
    CooldownLeft = AttackCooldown;
    PlayFlipbook(Anims.Attack, false);

    const bool bFacingRight = !Flipbook || FMath::Abs(Flipbook->GetRelativeRotation().Yaw) < 90.f;
    const FVector Offset = FVector(bFacingRight ? AttackRadius : -AttackRadius, 0.f, 0.f);
    const FVector Center = GetActorLocation() + Offset;

    TArray<FOverlapResult> Overlaps;
    FCollisionQueryParams Params(TEXT("HeroAttack"), false, this);
    GetWorld()->OverlapMultiByChannel(
        Overlaps, Center, FQuat::Identity, ECC_Pawn,
        FCollisionShape::MakeSphere(AttackRadius), Params);

    for (const FOverlapResult& Result : Overlaps)
    {
        if (APaperEnemy* Enemy = Cast<APaperEnemy>(Result.GetActor()))
        {
            if (UHealthComponent* EnemyHealth = Enemy->FindComponentByClass<UHealthComponent>())
            {
                EnemyHealth->ApplyDamage(AttackDamage);
            }
        }
    }

    GetWorldTimerManager().SetTimer(AttackTimer, this, &APaperHero::FinishAttack, AttackDuration, false);
}

void APaperHero::FinishAttack()
{
    bIsAttacking = false;
    UpdateAnimationState();
}

void APaperHero::RequestMedkit()
{
    ServerUseItem(FName(TEXT("Medkit")));
}

void APaperHero::RequestInvalidItem()
{
    ServerUseItem(FName(TEXT("FakeItem")));
}

bool APaperHero::CanUseMedkit(FString& OutReason) const
{
    if (KitCount <= 0)
    {
        OutReason = TEXT("аптечек больше нет");
        return false;
    }

    if (Health >= MaxHealth)
    {
        OutReason = TEXT("здоровье уже полное");
        return false;
    }

    if (Health <= 0)
    {
        OutReason = TEXT("персонаж без сознания");
        return false;
    }

    const float Now = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;
    if (Now - LastUseServerTime < UseCooldown)
    {
        OutReason = TEXT("кулдаун ещё не прошёл");
        return false;
    }

    return true;
}

void APaperHero::ServerUseItem_Implementation(FName ItemId)
{
    if (!HasAuthority())
    {
        return;
    }

    const FString ItemName = ItemId.ToString();
    UE_LOG(LogPaperNet, Log, TEXT("ServerUseItem from %s item=%s Health=%d Kits=%d"),
        *GetName(), *ItemName, Health, KitCount);

    if (ItemId != FName(TEXT("Medkit")))
    {
        const FString Reason = FString::Printf(TEXT("отклонено: неизвестный предмет %s"), *ItemName);
        UE_LOG(LogPaperNet, Warning, TEXT("%s"), *Reason);
        ClientUseItemResult(false, Reason);
        return;
    }

    FString Reason;
    if (!CanUseMedkit(Reason))
    {
        const FString Message = FString::Printf(TEXT("отклонено: %s"), *Reason);
        UE_LOG(LogPaperNet, Warning, TEXT("%s"), *Message);
        ClientUseItemResult(false, Message);
        return;
    }

    KitCount -= 1;
    Health = FMath::Clamp(Health + MedkitHeal, 0, MaxHealth);
    LastUseServerTime = GetWorld()->GetTimeSeconds();

    SyncHealthComponent();
    ApplyHealthVisuals();
    MulticastPlayHealEffect();

    const FString Ok = FString::Printf(TEXT("аптечка использована, HP %d, осталось %d"), Health, KitCount);
    UE_LOG(LogPaperNet, Log, TEXT("%s"), *Ok);
    ClientUseItemResult(true, Ok);
}

void APaperHero::ClientUseItemResult_Implementation(bool bSuccess, const FString& Message)
{
    UE_LOG(LogPaperNet, Log, TEXT("ClientUseItemResult success=%d %s"), bSuccess ? 1 : 0, *Message);

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 3.f, bSuccess ? FColor::Green : FColor::Red, Message);
    }

    if (APaperPlayerController* PC = Cast<APaperPlayerController>(GetController()))
    {
        PC->ShowUseItemResult(bSuccess, Message);
    }
}

void APaperHero::MulticastPlayHealEffect_Implementation()
{
    HealFlashLeft = 0.35f;
    if (Flipbook)
    {
        Flipbook->SetSpriteColor(FLinearColor(0.45f, 1.f, 0.55f));
    }

    UE_LOG(LogPaperNet, Log, TEXT("MulticastPlayHealEffect on %s"), *GetName());
}

void APaperHero::ApplyDamageOnServer(float Amount)
{
    if (!HasAuthority() || Amount <= 0.f || Health <= 0)
    {
        return;
    }

    Health = FMath::Clamp(Health - FMath::RoundToInt(Amount), 0, MaxHealth);
    SyncHealthComponent();
    ApplyHealthVisuals();
    UE_LOG(LogPaperNet, Log, TEXT("%s took damage, Health=%d"), *GetName(), Health);
}

void APaperHero::AddKitOnServer(int32 Amount)
{
    if (!HasAuthority() || Amount <= 0)
    {
        return;
    }

    KitCount += Amount;
    BindToHUD();
}

void APaperHero::OnRep_Health()
{
    UE_LOG(LogPaperNet, Log, TEXT("OnRep_Health %s Health=%d"), *GetName(), Health);
    SyncHealthComponent();
    ApplyHealthVisuals();
}

void APaperHero::OnRep_KitCount()
{
    UE_LOG(LogPaperNet, Log, TEXT("OnRep_KitCount %s Kits=%d"), *GetName(), KitCount);
    BindToHUD();
}

void APaperHero::SyncHealthComponent()
{
    if (HealthComp)
    {
        HealthComp->ApplyReplicatedState(static_cast<float>(Health), static_cast<float>(MaxHealth));
    }
}

void APaperHero::ApplyHealthVisuals()
{
    const float Percent = MaxHealth > 0 ? static_cast<float>(Health) / static_cast<float>(MaxHealth) : 0.f;
    FLinearColor Color = FLinearColor::White;
    if (Percent <= 0.35f)
    {
        Color = FLinearColor(1.f, 0.45f, 0.45f);
    }
    else if (Percent <= 0.7f)
    {
        Color = FLinearColor(1.f, 0.92f, 0.45f);
    }

    if (Flipbook && HealFlashLeft <= 0.f)
    {
        Flipbook->SetSpriteColor(Color);
    }

    BindToHUD();
}

void APaperHero::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    if (CooldownLeft > 0.f)
    {
        CooldownLeft -= DeltaSeconds;
    }

    if (HealFlashLeft > 0.f)
    {
        HealFlashLeft -= DeltaSeconds;
        if (HealFlashLeft <= 0.f)
        {
            ApplyHealthVisuals();
        }
    }

    UpdateAnimationState();
}

void APaperHero::UpdateAnimationState()
{
    if (!Flipbook || bIsDead || bIsAttacking)
    {
        return;
    }

    const UCharacterMovementComponent* Move = GetCharacterMovement();
    const bool bFalling = Move->IsFalling();
    const float Speed = GetVelocity().Size2D();

    UPaperFlipbook* Desired = Anims.Idle;

    if (bFalling)
    {
        Desired = GetVelocity().Z > 0.f ? Anims.Jump : Anims.Fall;
    }
    else if (Speed > 10.f)
    {
        Desired = Anims.Run;
    }

    if (Desired && Desired != CurrentFlipbook)
    {
        PlayFlipbook(Desired, !bFalling);
    }

    if (!bFalling)
    {
        Flipbook->SetPlayRate(Speed > 10.f ? FMath::Clamp(Speed / 600.f, 0.6f, 1.6f) : 1.f);
    }
}

void APaperHero::PlayFlipbook(UPaperFlipbook* NewFlipbook, bool bLoop)
{
    if (!NewFlipbook || !Flipbook)
    {
        return;
    }

    CurrentFlipbook = NewFlipbook;
    Flipbook->Stop();
    Flipbook->SetFlipbook(NewFlipbook);
    Flipbook->SetLooping(bLoop);
    Flipbook->PlayFromStart();
}

void APaperHero::UpdateFacing(float Horizontal)
{
    if (FMath::IsNearlyZero(Horizontal) || !Flipbook)
    {
        return;
    }

    const bool bGoingRight = Horizontal > 0.f;
    Flipbook->SetRelativeRotation(FRotator(0.f, bGoingRight ? 0.f : 180.f, 0.f));
}

void APaperHero::AddCoins(int32 Amount)
{
    if (!HasAuthority())
    {
        return;
    }

    Coins += Amount;
    BindToHUD();
}

void APaperHero::HandleHealthChanged(float NewHealth, float MaxHealthValue)
{
    if (NewHealth < MaxHealthValue && !bIsDead)
    {
        if (Anims.Hit && !bIsAttacking)
        {
            PlayFlipbook(Anims.Hit, false);
            bIsAttacking = true;
            GetWorldTimerManager().SetTimer(AttackTimer, this, &APaperHero::FinishAttack, 0.2f, false);
        }
    }
}

void APaperHero::HandleDied(AActor* DeadActor)
{
    if (bIsDead)
    {
        return;
    }

    bIsDead = true;
    DisableInput(Cast<APlayerController>(GetController()));
    GetCharacterMovement()->DisableMovement();
    PlayFlipbook(Anims.Death, false);

    if (APaperGameMode* GM = GetWorld()->GetAuthGameMode<APaperGameMode>())
    {
        GM->HandleHeroDeath();
    }
}
