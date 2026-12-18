#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PaperAnimSet.h"
#include "PaperHero.generated.h"

class UPaperFlipbookComponent;
class UPaperFlipbook;
class UHealthComponent;
class USpringArmComponent;
class UCameraComponent;
class UInputAction;
class UInputMappingContext;
struct FInputActionValue;

UCLASS()
class PAPERPRACTICE_API APaperHero : public ACharacter
{
    GENERATED_BODY()

public:
    APaperHero();

    virtual void Tick(float DeltaSeconds) override;

    UFUNCTION(BlueprintCallable, Category = "Score")
    void AddCoins(int32 Amount);

    UFUNCTION(BlueprintPure, Category = "Score")
    int32 GetCoins() const { return Coins; }

    UHealthComponent* GetHealthComponent() const { return Health; }

    // Привязать HUD к здоровью героя (вызывается безопасно сколько угодно раз)
    void BindToHUD();

protected:
    virtual void BeginPlay() override;
    virtual void OnConstruction(const FTransform& Transform) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    virtual void PossessedBy(AController* NewController) override;

    void Move(const FInputActionValue& Value);
    void StartJump();
    void StopJump();
    void Attack();
    void FinishAttack();

    void ApplyDefaultMappingContext();
    void UpdateFacing(float Horizontal);
    void UpdateAnimationState();
    void PlayFlipbook(UPaperFlipbook* NewFlipbook, bool bLoop);

    UFUNCTION()
    void HandleHealthChanged(float NewHealth, float MaxHealth);

    UFUNCTION()
    void HandleDied(AActor* DeadActor);

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Paper")
    TObjectPtr<UPaperFlipbookComponent> Flipbook;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
    TObjectPtr<UCameraComponent> SideViewCamera;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Health")
    TObjectPtr<UHealthComponent> Health;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputMappingContext> DefaultContext;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> MoveAction;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> JumpAction;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> AttackAction;

    UPROPERTY(EditDefaultsOnly, Category = "Anim")
    FPaperAnimSet Anims;

    UPROPERTY(EditDefaultsOnly, Category = "Combat", meta = (ClampMin = "0.0"))
    float AttackDamage = 25.f;

    UPROPERTY(EditDefaultsOnly, Category = "Combat", meta = (ClampMin = "0.0"))
    float AttackRadius = 60.f;

    UPROPERTY(EditDefaultsOnly, Category = "Combat", meta = (ClampMin = "0.0"))
    float AttackCooldown = 0.45f;

    UPROPERTY(EditDefaultsOnly, Category = "Combat", meta = (ClampMin = "0.0"))
    float AttackDuration = 0.3f;

    UPROPERTY(BlueprintReadOnly, Category = "Score")
    int32 Coins = 0;

private:
    UPROPERTY(Transient)
    TObjectPtr<UPaperFlipbook> CurrentFlipbook;

    FTimerHandle AttackTimer;
    float CooldownLeft = 0.f;
    bool bIsAttacking = false;
    bool bIsDead = false;
};