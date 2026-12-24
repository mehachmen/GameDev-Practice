#include "PaperEnemy.h"

#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "HealthComponent.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "PaperFlipbook.h"
#include "PaperFlipbookComponent.h"
#include "PaperHero.h"
#include "TimerManager.h"

APaperEnemy::APaperEnemy()
{
    PrimaryActorTick.bCanEverTick = true;

    bReplicates = true;
    SetReplicateMovement(true);
    bAlwaysRelevant = true;

    GetCapsuleComponent()->InitCapsuleSize(28.f, 50.f);

    // У врага нет AIController: без флага CharacterMovement не тикает
    UCharacterMovementComponent* Move = GetCharacterMovement();
    Move->bConstrainToPlane = true;
    Move->SetPlaneConstraintNormal(FVector(0.f, 1.f, 0.f));
    Move->bOrientRotationToMovement = false;
    Move->bRunPhysicsWithNoController = true;
    Move->GravityScale = 1.75f;

    // Overlap по Pawn — иначе NotifyActorBeginOverlap не сработает при касании героя
    GetCapsuleComponent()->SetGenerateOverlapEvents(true);
    GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

    Flipbook = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Flipbook"));
    Flipbook->SetupAttachment(RootComponent);
    Flipbook->SetRelativeLocation(FVector(0.f, 0.f, -50.f));
    Flipbook->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Flipbook->SetCastShadow(false);

    Health = CreateDefaultSubobject<UHealthComponent>(TEXT("Health"));
}

void APaperEnemy::BeginPlay()
{
    Super::BeginPlay();

    StartLocation = GetActorLocation();
    CooldownLeft = 0.f;

    if (UCharacterMovementComponent* Move = GetCharacterMovement())
    {
        Move->MaxWalkSpeed = PatrolSpeed;   // применяем значение из Blueprint
    }

    if (Health)
    {
        Health->OnHealthChanged.AddDynamic(this, &APaperEnemy::HandleDamaged);
        Health->OnDied.AddDynamic(this, &APaperEnemy::HandleDied);
    }

    // В задании флипбук включается только в реакции на удар. Без старта Run компонент пустой.
    if (Flipbook && Anims.Run)
    {
        Flipbook->SetFlipbook(Anims.Run);
        Flipbook->SetLooping(true);
        Flipbook->PlayFromStart();
    }
}

void APaperEnemy::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    if (!HasAuthority())
    {
        return;
    }

    if (CooldownLeft > 0.f)
    {
        CooldownLeft -= DeltaSeconds;
    }

    if (bIsDead || !Health || !Health->IsAlive())
    {
        return;
    }

    const float Offset = GetActorLocation().X - StartLocation.X;

    if (bGoingRight && Offset >= PatrolDistance)
    {
        bGoingRight = false;
    }
    else if (!bGoingRight && Offset <= 0.f)
    {
        bGoingRight = true;
    }

    AddMovementInput(FVector::ForwardVector, bGoingRight ? 1.f : -1.f);

    if (Flipbook)
    {
        // Рисунок врага смотрит в камеру с противоположной стороны относительно героя.
        Flipbook->SetWorldRotation(FRotator(0.f, bGoingRight ? 180.f : 0.f, 0.f));
    }
}

void APaperEnemy::NotifyActorBeginOverlap(AActor* OtherActor)
{
    Super::NotifyActorBeginOverlap(OtherActor);

    if (bIsDead || CooldownLeft > 0.f)
    {
        return;
    }

    if (!HasAuthority())
    {
        return;
    }

    if (APaperHero* Hero = Cast<APaperHero>(OtherActor))
    {
        Hero->ApplyDamageOnServer(ContactDamage);
        CooldownLeft = DamageCooldown;
    }
}

void APaperEnemy::HandleDamaged(float NewHealth, float MaxHealth)
{
    if (bIsDead || NewHealth <= 0.f)
    {
        return;
    }

    // Короткая реакция на удар: кадр Hit вместо бега
    if (Anims.Hit && Flipbook)
    {
        Flipbook->Stop();
        Flipbook->SetFlipbook(Anims.Hit);
        Flipbook->SetLooping(false);
        Flipbook->PlayFromStart();

        GetWorldTimerManager().SetTimer(HitTimer, [this]()
        {
            if (!bIsDead && Anims.Run && Flipbook)
            {
                Flipbook->SetFlipbook(Anims.Run);
                Flipbook->SetLooping(true);
                Flipbook->Play();
            }
        }, 0.2f, false);
    }

    if (HitSound)
    {
        UGameplayStatics::SpawnSoundAtLocation(this, HitSound, GetActorLocation());
    }
}

void APaperEnemy::HandleDied(AActor* DeadActor)
{
    if (bIsDead)
    {
        return;
    }

    bIsDead = true;
    GetWorldTimerManager().ClearTimer(HitTimer);
    GetCharacterMovement()->DisableMovement();
    GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    if (Flipbook && Anims.Death)
    {
        Flipbook->Stop();
        Flipbook->SetFlipbook(Anims.Death);
        Flipbook->SetLooping(false);
        Flipbook->PlayFromStart();
    }

    if (DeathEffect)
    {
        // bAutoDestroy = true: компонент эффекта удалится сам
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(
            this, DeathEffect, GetActorLocation(), FRotator::ZeroRotator, FVector(1.f), true);
    }

    if (DeathSound)
    {
        UGameplayStatics::SpawnSoundAtLocation(this, DeathSound, GetActorLocation());
    }

    // Оставляем труп на 1,2 с, затем удаляем актор
    SetLifeSpan(1.2f);
}