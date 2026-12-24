#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "PaperPlayerController.generated.h"

class UPaperHUD;
class APaperHero;

UCLASS()
class PAPERPRACTICE_API APaperPlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    APaperPlayerController();

    UPaperHUD* GetHUDWidget() const { return HUDWidget; }

    // Связывает HUD с героем, если оба уже созданы. Идемпотентно.
    void TryBindHero(APaperHero* Hero);
    void ShowUseItemResult(bool bSuccess, const FString& Message);

    UFUNCTION(BlueprintCallable, Category = "UI")
    void TogglePause();

protected:
    virtual void BeginPlay() override;
    virtual void SetupInputComponent() override;

    UPROPERTY(EditDefaultsOnly, Category = "UI")
    TSubclassOf<UPaperHUD> HUDClass;

    UPROPERTY(Transient)
    TObjectPtr<UPaperHUD> HUDWidget;
};