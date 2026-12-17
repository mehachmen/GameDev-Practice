#include "PaperGameMode.h"

#include "PaperHero.h"
#include "PaperPlayerController.h"

APaperGameMode::APaperGameMode()
{
    DefaultPawnClass = APaperHero::StaticClass();
    PlayerControllerClass = APaperPlayerController::StaticClass();
}
