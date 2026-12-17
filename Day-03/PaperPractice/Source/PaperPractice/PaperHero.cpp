#include "PaperHero.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "HealthComponent.h"
#include "HeroStats.h"
#include "InputActionValue.h"
#include "PaperBullet.h"
#include "PaperFlipbook.h"
#include "PaperFlipbookComponent.h"
#include "GameFramework/SpringArmComponent.h"

APaperHero::APaperHero()
{
    PrimaryActorTick.bCanEverTick = true;

    // Капсула: ширина под спрайт, высота — под рост персонажа
    GetCapsuleComponent()->InitCapsuleSize(30.f, 60.f);

    // Движение в плоскости X–Z: никакой «глубины»
    UCharacterMovementComponent* Move = GetCharacterMovement();
    Move->bConstrainToPlane = true;
    Move->SetPlaneConstraintNormal(FVector(0.f, 1.f, 0.f));
    Move->bOrientRotationToMovement = false;
    Move->MaxWalkSpeed = 600.f;
    Move->JumpZVelocity = 900.f;
    Move->AirControl = 0.6f;
    Move->GravityScale = 1.75f;

    // Камера не крутится за мышью: это сайдскроллер
    bUseControllerRotationYaw = false;

    // Пустой скелетный меш персонажа не рисуем: тело — это Flipbook.
    GetMesh()->SetVisibility(false);
    GetMesh()->SetHiddenInGame(true);
    GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    Flipbook = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Flipbook"));
    Flipbook->SetupAttachment(RootComponent);
    Flipbook->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Flipbook->SetCastShadow(false);
    // Спрайт Paper2D уже стоит в плоскости XZ. Дополнительный Roll кладёт его плашмя,
    // и боковая камера видит только ребро. Pivot — низ по центру, ноги у дна капсулы.
    Flipbook->SetRelativeLocation(FVector(0.f, 0.f, -60.f));
    Flipbook->SetRelativeRotation(FRotator::ZeroRotator);
    Flipbook->SetRelativeScale3D(FVector(1.f));

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 800.f;
    CameraBoom->bDoCollisionTest = false;
    CameraBoom->bUsePawnControlRotation = false;
    // Yaw = -90°: камера смотрит вдоль -Y, экранный «вправо» = +X
    CameraBoom->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));

    SideViewCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("SideViewCamera"));
    // Без сокета камера остаётся в корне стрелы, то есть внутри капсулы и в плоскости спрайта.
    SideViewCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    SideViewCamera->ProjectionMode = ECameraProjectionMode::Orthographic;
    SideViewCamera->OrthoWidth = 1200.f;
    // Автоплоскости в боковом виде уезжают в ноль и дают чёрный кадр.
    // Отрицательная ближняя плоскость — штатное значение ортокамеры: спрайт перед камерой попадает в кадр.
    SideViewCamera->bAutoCalculateOrthoPlanes = false;
    SideViewCamera->bUpdateOrthoPlanes = false;
    SideViewCamera->bUseCameraHeightAsViewTarget = false;
    SideViewCamera->SetOrthoNearClipPlane(-2000.f);
    SideViewCamera->SetOrthoFarClipPlane(200000.f);
    SideViewCamera->bUsePawnControlRotation = false;

    Health = CreateDefaultSubobject<UHealthComponent>(TEXT("Health"));

    BulletClass = APaperBullet::StaticClass();
}

void APaperHero::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);

    // Применяется и в редакторе: удобно подбирать стартовую анимацию
    if (Flipbook && IdleFlipbook)
    {
        Flipbook->SetFlipbook(IdleFlipbook);
        CurrentFlipbook = IdleFlipbook;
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

    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
            ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
        {
            Subsystem->AddMappingContext(DefaultContext, 0);
        }
    }

    PlayFlipbook(IdleFlipbook, true);

    // UObject без места в мире. Outer — герой, плюс UPROPERTY, иначе GC его заберёт.
    Stats = NewObject<UHeroStats>(this, UHeroStats::StaticClass());

    // Актор в мире: нужен UWorld и трансформ. Сразу Destroy — пример из задания, пуля не остаётся в капсуле.
    FActorSpawnParameters Params;
    Params.Owner = this;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    const FTransform MuzzleTransform = GetActorTransform();
    APaperBullet* Bullet = GetWorld()->SpawnActor<APaperBullet>(BulletClass, MuzzleTransform, Params);
    if (Bullet)
    {
        Bullet->Destroy();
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

    if (Stats)
    {
        Stats->RegisterJump();
    }
}

void APaperHero::StopJump()
{
    StopJumping();
}

void APaperHero::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    UpdateAnimationState();
}

void APaperHero::UpdateAnimationState()
{
    if (bIsDead)
    {
        return;
    }

    const UCharacterMovementComponent* Move = GetCharacterMovement();
    const bool bFalling = Move->IsFalling();
    const float Speed = GetVelocity().Size2D();

    UPaperFlipbook* Desired = IdleFlipbook;

    if (bFalling)
    {
        Desired = GetVelocity().Z > 0.f ? JumpFlipbook : FallFlipbook;
    }
    else if (Speed > 10.f)
    {
        Desired = RunFlipbook;
    }

    if (Desired && Desired != CurrentFlipbook)
    {
        PlayFlipbook(Desired, !bFalling);
    }

    // Скорость бега подстраивает скорость анимации: нет «скольжения»
    if (!bFalling && Flipbook)
    {
        Flipbook->SetPlayRate(FMath::Clamp(Speed / 600.f, 0.6f, 1.6f));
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
}

void APaperHero::HandleHealthChanged(float NewHealth, float MaxHealth)
{
    // здесь позже появится связь с HUD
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
    PlayFlipbook(DeathFlipbook, false);
}
