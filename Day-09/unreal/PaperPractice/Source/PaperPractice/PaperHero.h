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
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    UFUNCTION(BlueprintCallable, Category = "Score")
    void AddCoins(int32 Amount);

    UFUNCTION(BlueprintPure, Category = "Score")
    int32 GetCoins() const { return Coins; }

    UHealthComponent* GetHealthComponent() const { return HealthComp; }

    int32 GetHealth() const { return Health; }
    int32 GetKitCount() const { return KitCount; }

    // Привязать HUD к здоровью героя (вызывается безопасно сколько угодно раз)
    void BindToHUD();

    void ApplyDamageOnServer(float Amount);
    void AddKitOnServer(int32 Amount);

    UFUNCTION(Server, Reliable)
    void ServerUseItem(FName ItemId);

    UFUNCTION(Client, Reliable)
    void ClientUseItemResult(bool bSuccess, const FString& Message);

    UFUNCTION(NetMulticast, Unreliable)
    void MulticastPlayHealEffect();

    UFUNCTION(Server, Reliable)
    void ServerAttack();

protected:
    virtual void BeginPlay() override;
    virtual void OnConstruction(const FTransform& Transform) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    virtual void PossessedBy(AController* NewController) override;
    virtual void OnRep_Controller() override;

    UFUNCTION()
    void OnRep_Health();

    UFUNCTION()
    void OnRep_KitCount();

    void Move(const FInputActionValue& Value);
    void StartJump();
    void StopJump();
    void Attack();
    void FinishAttack();
    void RequestMedkit();
    void RequestInvalidItem();
    void PerformAttack();

    void ApplyDefaultMappingContext();
    void UpdateFacing(float Horizontal);
    void UpdateAnimationState();
    void PlayFlipbook(UPaperFlipbook* NewFlipbook, bool bLoop);
    void SyncHealthComponent();
    void ApplyHealthVisuals();
    bool CanUseMedkit(FString& OutReason) const;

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
    TObjectPtr<UHealthComponent> HealthComp;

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

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Score")
    int32 Coins = 0;

    UPROPERTY(ReplicatedUsing = OnRep_Health, BlueprintReadOnly, Category = "Stats")
    int32 Health = 70;

    UPROPERTY(ReplicatedUsing = OnRep_KitCount, BlueprintReadOnly, Category = "Stats")
    int32 KitCount = 2;

    UPROPERTY(EditDefaultsOnly, Category = "Stats")
    int32 MaxHealth = 100;

    UPROPERTY(EditDefaultsOnly, Category = "Stats")
    int32 MedkitHeal = 30;

    UPROPERTY(EditDefaultsOnly, Category = "Stats")
    float UseCooldown = 2.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Network")
    float CharacterCullDistance = 900.f;

private:
    UPROPERTY(Transient)
    TObjectPtr<UPaperFlipbook> CurrentFlipbook;

    FTimerHandle AttackTimer;
    float CooldownLeft = 0.f;
    float LastUseServerTime = -1000.f;
    float HealFlashLeft = 0.f;
    bool bIsAttacking = false;
    bool bIsDead = false;
};
