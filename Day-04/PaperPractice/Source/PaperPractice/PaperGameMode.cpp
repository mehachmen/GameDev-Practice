#include "PaperGameMode.h"

#include "Kismet/GameplayStatics.h"
#include "PaperHero.h"
#include "PaperPlayerController.h"
#include "TimerManager.h"

APaperGameMode::APaperGameMode()
{
    DefaultPawnClass = APaperHero::StaticClass();
    PlayerControllerClass = APaperPlayerController::StaticClass();
}

void APaperGameMode::HandleHeroDeath()
{
    FTimerHandle RestartTimer;
    GetWorldTimerManager().SetTimer(RestartTimer, [this]()
    {
        const FString LevelName = UGameplayStatics::GetCurrentLevelName(this, true);
        UGameplayStatics::OpenLevel(this, FName(*LevelName));
    }, RestartDelay, false);
}
