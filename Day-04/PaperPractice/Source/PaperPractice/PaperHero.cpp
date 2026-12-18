#include "PaperHero.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Engine/OverlapResult.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "HealthComponent.h"
#include "InputActionValue.h"
#include "PaperEnemy.h"
#include "PaperGameMode.h"
#include "PaperHUD.h"
#include "PaperPlayerController.h"
#include "PaperFlipbook.h"
#include "PaperFlipbookComponent.h"
#include "TimerManager.h"

APaperHero::APaperHero()
{
    PrimaryActorTick.bCanEverTick = true;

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

    Health = CreateDefaultSubobject<UHealthComponent>(TEXT("Health"));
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

    if (Health)
    {
        Health->OnHealthChanged.AddDynamic(this, &APaperHero::HandleHealthChanged);
        Health->OnDied.AddDynamic(this, &APaperHero::HandleDied);
    }

    ApplyDefaultMappingContext();
    PlayFlipbook(Anims.Idle, true);

    // HUD мог создаться раньше или позже — пробуем привязаться сейчас
    BindToHUD();
}

void APaperHero::PossessedBy(AController* NewController)
{
    Super::PossessedBy(NewController);

    // Контроллер появился: добавляем контекст и пробуем привязать HUD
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
    if (bIsDead || bIsAttacking || CooldownLeft > 0.f)
    {
        return;
    }

    bIsAttacking = true;
    CooldownLeft = AttackCooldown;
    PlayFlipbook(Anims.Attack, false);

    // Зона удара — сфера перед персонажем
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

void APaperHero::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    if (CooldownLeft > 0.f)
    {
        CooldownLeft -= DeltaSeconds;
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
    Coins += Amount;

    if (APaperPlayerController* PC = Cast<APaperPlayerController>(GetController()))
    {
        if (UPaperHUD* HUD = PC->GetHUDWidget())
        {
            HUD->SetCoins(Coins);
        }
    }
}

void APaperHero::HandleHealthChanged(float NewHealth, float MaxHealth)
{
    // Вспышку при попадании удобнее делать в Blueprint-наследнике
    if (NewHealth < MaxHealth && !bIsDead)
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