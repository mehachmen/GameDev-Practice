#include "PaperPlayerController.h"

#include "Blueprint/UserWidget.h"
#include "PaperHUD.h"
#include "PaperHero.h"

APaperPlayerController::APaperPlayerController()
{
    bShowMouseCursor = false;
}

void APaperPlayerController::BeginPlay()
{
    Super::BeginPlay();

    if (!IsLocalController())
    {
        return;
    }

    SetInputMode(FInputModeGameOnly());

    if (HUDClass)
    {
        HUDWidget = CreateWidget<UPaperHUD>(this, HUDClass);
        if (HUDWidget)
        {
            HUDWidget->AddToViewport(0);
        }

        // Если пешка уже заспавнена к этому моменту — привязываем HUD сразу
        TryBindHero(Cast<APaperHero>(GetPawn()));
    }
}

void APaperPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();

    if (InputComponent)
    {
        // Иначе Esc не снимет паузу: мир остановлен и обычный ввод не тикает
        FInputKeyBinding& PauseBinding = InputComponent->BindKey(EKeys::Escape, IE_Pressed, this, &APaperPlayerController::TogglePause);
        PauseBinding.bExecuteWhenPaused = true;
    }
}

void APaperPlayerController::TryBindHero(APaperHero* Hero)
{
    if (!HUDWidget || !Hero)
    {
        return;
    }

    HUDWidget->BindToHealthComponent(Hero->GetHealthComponent());
    HUDWidget->SetCoins(Hero->GetCoins());
    HUDWidget->SetKits(Hero->GetKitCount());
}

void APaperPlayerController::ShowUseItemResult(bool bSuccess, const FString& Message)
{
    if (HUDWidget)
    {
        HUDWidget->SetUseItemResult(Message, bSuccess);
    }
}

void APaperPlayerController::TogglePause()
{
    const bool bPaused = !IsPaused();
    SetPause(bPaused);

    if (bPaused)
    {
        FInputModeGameAndUI Mode;
        if (HUDWidget)
        {
            Mode.SetWidgetToFocus(HUDWidget->TakeWidget());
        }
        Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
        SetInputMode(Mode);
        bShowMouseCursor = true;
    }
    else
    {
        SetInputMode(FInputModeGameOnly());
        bShowMouseCursor = false;
    }

    if (HUDWidget)
    {
        HUDWidget->SetPauseVisible(IsPaused());
    }
}