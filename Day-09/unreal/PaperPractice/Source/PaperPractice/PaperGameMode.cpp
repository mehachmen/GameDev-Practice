#include "PaperGameMode.h"

#include "EngineUtils.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"
#include "PaperHero.h"
#include "PaperPlayerController.h"
#include "TimerManager.h"

APaperGameMode::APaperGameMode()
{
    DefaultPawnClass = APaperHero::StaticClass();
    PlayerControllerClass = APaperPlayerController::StaticClass();
}

void APaperGameMode::BeginPlay()
{
    Super::BeginPlay();

    if (AGameStateBase* GS = GetGameState<AGameStateBase>())
    {
        GS->bAlwaysRelevant = true;
    }

    int32 StartCount = 0;
    FVector FirstStart = FVector::ZeroVector;
    for (TActorIterator<APlayerStart> It(GetWorld()); It; ++It)
    {
        if (StartCount == 0)
        {
            FirstStart = It->GetActorLocation();
        }
        ++StartCount;
    }

    if (StartCount < 2)
    {
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        GetWorld()->SpawnActor<APlayerStart>(
            APlayerStart::StaticClass(), FirstStart + FVector(280.f, 0.f, 0.f), FRotator::ZeroRotator, Params);
    }
}

void APaperGameMode::HandleHeroDeath()
{
    // В сетевой сессии нельзя перезагружать карту: второй игрок тоже вылетит.
    if (GetNetMode() != NM_Standalone)
    {
        return;
    }

    FTimerHandle RestartTimer;
    GetWorldTimerManager().SetTimer(RestartTimer, [this]()
    {
        const FString LevelName = UGameplayStatics::GetCurrentLevelName(this, true);
        UGameplayStatics::OpenLevel(this, FName(*LevelName));
    }, RestartDelay, false);
}
