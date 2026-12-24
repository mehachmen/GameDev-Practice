#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PaperHUD.generated.h"

class UProgressBar;
class UTextBlock;
class UButton;
class UHealthComponent;
class APaperPlayerController;

UCLASS()
class PAPERPRACTICE_API UPaperHUD : public UUserWidget
{
    GENERATED_BODY()

public:
    // Вызывается персонажем, когда тот получил контроллер
    UFUNCTION(BlueprintCallable, Category = "HUD")
    void BindToHealthComponent(UHealthComponent* InHealth);

    UFUNCTION(BlueprintCallable, Category = "HUD")
    void SetCoins(int32 InCoins);

    void SetKits(int32 InKits);
    void SetUseItemResult(const FString& Text, bool bSuccess);
    void SetPauseVisible(bool bVisible);

protected:
    virtual void NativeConstruct() override;
    virtual void NativeDestruct() override;

    UFUNCTION()
    void HandleHealthChanged(float NewHealth, float MaxHealth);

    UFUNCTION()
    void HandleDied(AActor* DeadActor);

    UFUNCTION()
    void HandlePauseClicked();

    void BuildPauseMenu();

    // Имена должны совпадать с виджетами в WBP_HUD
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UProgressBar> HealthBar;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> ScoreText;

    UPROPERTY(meta = (BindWidgetOptional))
    TObjectPtr<UButton> PauseButton;

    UPROPERTY(meta = (BindWidgetOptional))
    TObjectPtr<UTextBlock> HealthText;

private:
    UPROPERTY(Transient)
    TObjectPtr<UHealthComponent> BoundHealth;

    int32 CachedCoins = 0;
    int32 CachedKits = 0;
    void RefreshScoreText();
};