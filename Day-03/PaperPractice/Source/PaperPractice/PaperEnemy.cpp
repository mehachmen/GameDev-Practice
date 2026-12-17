#include "PaperEnemy.h"

#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "HealthComponent.h"
#include "PaperFlipbook.h"
#include "PaperFlipbookComponent.h"
#include "PaperHero.h"

APaperEnemy::APaperEnemy()
{
    PrimaryActorTick.bCanEverTick = true;

    GetCapsuleComponent()->InitCapsuleSize(28.f, 50.f);

    UCharacterMovementComponent* Move = GetCharacterMovement();
    Move->bConstrainToPlane = true;
    Move->SetPlaneConstraintNormal(FVector(0.f, 1.f, 0.f));
    Move->bOrientRotationToMovement = false;
    Move->MaxWalkSpeed = PatrolSpeed;
    Move->GravityScale = 1.75f;

    Flipbook = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Flipbook"));
    Flipbook->SetupAttachment(RootComponent);
    Flipbook->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Flipbook->SetRelativeRotation(FRotator::ZeroRotator);

    Health = CreateDefaultSubobject<UHealthComponent>(TEXT("Health"));
}

void APaperEnemy::BeginPlay()
{
    Super::BeginPlay();

    StartLocation = GetActorLocation();
    CooldownLeft = 0.f;
}

void APaperEnemy::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    if (CooldownLeft > 0.f)
    {
        CooldownLeft -= DeltaSeconds;
    }

    if (!Health || !Health->IsAlive())
    {
        return;
    }

    // Патруль по X между StartLocation и StartLocation + PatrolDistance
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
        Flipbook->SetRelativeRotation(FRotator(0.f, bGoingRight ? 0.f : 180.f, 0.f));
        Flipbook->SetPlayRate(PatrolSpeed / 200.f);
    }
}

void APaperEnemy::NotifyActorBeginOverlap(AActor* OtherActor)
{
    Super::NotifyActorBeginOverlap(OtherActor);

    if (CooldownLeft > 0.f)
    {
        return;
    }

    // Урон получает только герой и только если он жив
    if (APaperHero* Hero = Cast<APaperHero>(OtherActor))
    {
        if (UHealthComponent* HeroHealth = Hero->FindComponentByClass<UHealthComponent>())
        {
            HeroHealth->ApplyDamage(ContactDamage);
            CooldownLeft = DamageCooldown;
        }
    }
}
