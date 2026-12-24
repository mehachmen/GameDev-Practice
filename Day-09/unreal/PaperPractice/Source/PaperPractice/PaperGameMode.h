#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "PaperGameMode.generated.h"

UCLASS()
class PAPERPRACTICE_API APaperGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    APaperGameMode();

    // Вызывается персонажем при смерти
    UFUNCTION(BlueprintCallable, Category = "Game")
    void HandleHeroDeath();

protected:
    virtual void BeginPlay() override;

protected:
    UPROPERTY(EditDefaultsOnly, Category = "Game", meta = (ClampMin = "0.0"))
    float RestartDelay = 1.5f;
};