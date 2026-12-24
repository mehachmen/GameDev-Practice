#include "PaperHUD.h"

#include "Engine/Engine.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/NativeWidgetHost.h"
#include "Components/Overlay.h"
#include "Components/OverlaySlot.h"
#include "Components/ProgressBar.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "HealthComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "PaperPlayerController.h"
#include "Styling/CoreStyle.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Text/STextBlock.h"

#define LOCTEXT_NAMESPACE "PaperHUD"

void UPaperHUD::NativeConstruct()
{
    Super::NativeConstruct();

    if (PauseButton)
    {
        PauseButton->OnClicked.AddDynamic(this, &UPaperHUD::HandlePauseClicked);
    }

    if (ScoreText)
    {
        ScoreText->SetText(FText::Format(LOCTEXT("Score", "Монеты: {0}"), FText::AsNumber(0)));
    }

    SetIsFocusable(true);
    BuildPauseMenu();
}

void UPaperHUD::BuildPauseMenu()
{
    if (!WidgetTree || GetWidgetFromName(TEXT("PauseMenu")))
    {
        return;
    }

    UPanelWidget* Root = Cast<UPanelWidget>(GetRootWidget());
    if (!Root)
    {
        return;
    }

    UBorder* PauseMenu = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("PauseMenu"));
    PauseMenu->SetBrushColor(FLinearColor(0.02f, 0.03f, 0.05f, 0.72f));
    PauseMenu->SetVisibility(ESlateVisibility::Collapsed);

    UVerticalBox* Column = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("PauseColumn"));

    UTextBlock* Title = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("PauseTitle"));
    Title->SetText(LOCTEXT("PauseTitle", "Пауза"));
    FSlateFontInfo TitleFont = Title->GetFont();
    TitleFont.Size = 42;
    Title->SetFont(TitleFont);
    Title->SetColorAndOpacity(FSlateColor(FLinearColor::White));
    if (UVerticalBoxSlot* TitleSlot = Column->AddChildToVerticalBox(Title))
    {
        TitleSlot->SetHorizontalAlignment(HAlign_Center);
        TitleSlot->SetPadding(FMargin(0.f, 0.f, 0.f, 24.f));
    }

    auto AddHostedButton = [this, Column](const FText& Caption, FOnClicked OnClicked)
    {
        USizeBox* Size = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass());
        Size->SetWidthOverride(240.f);
        Size->SetHeightOverride(52.f);

        UNativeWidgetHost* Host = WidgetTree->ConstructWidget<UNativeWidgetHost>(UNativeWidgetHost::StaticClass());
        Host->SetContent(
            SNew(SButton)
            .HAlign(HAlign_Center)
            .VAlign(VAlign_Center)
            .OnClicked(OnClicked)
            [
                SNew(STextBlock)
                .Text(Caption)
                .Justification(ETextJustify::Center)
                .Font(FCoreStyle::GetDefaultFontStyle("Regular", 22))
            ]);
        Size->AddChild(Host);

        if (UVerticalBoxSlot* Slot = Column->AddChildToVerticalBox(Size))
        {
            Slot->SetHorizontalAlignment(HAlign_Center);
            Slot->SetPadding(FMargin(0.f, 8.f));
        }
    };

    TWeakObjectPtr<UPaperHUD> WeakThis(this);
    AddHostedButton(LOCTEXT("Resume", "Продолжить"), FOnClicked::CreateLambda([WeakThis]()
    {
        if (UPaperHUD* Self = WeakThis.Get())
        {
            if (APaperPlayerController* PC = Cast<APaperPlayerController>(Self->GetOwningPlayer()))
            {
                PC->TogglePause();
            }
        }
        return FReply::Handled();
    }));
    AddHostedButton(LOCTEXT("Quit", "Выход"), FOnClicked::CreateLambda([WeakThis]()
    {
        if (UPaperHUD* Self = WeakThis.Get())
        {
            UKismetSystemLibrary::QuitGame(Self, Self->GetOwningPlayer(), EQuitPreference::Quit, false);
        }
        return FReply::Handled();
    }));

    UOverlay* Center = WidgetTree->ConstructWidget<UOverlay>(UOverlay::StaticClass(), TEXT("PauseCenter"));
    if (UOverlaySlot* ColumnSlot = Cast<UOverlaySlot>(Center->AddChild(Column)))
    {
        ColumnSlot->SetHorizontalAlignment(HAlign_Center);
        ColumnSlot->SetVerticalAlignment(VAlign_Center);
    }
    PauseMenu->SetContent(Center);

    if (UOverlaySlot* MenuSlot = Cast<UOverlaySlot>(Root->AddChild(PauseMenu)))
    {
        MenuSlot->SetHorizontalAlignment(HAlign_Fill);
        MenuSlot->SetVerticalAlignment(VAlign_Fill);
    }
}

void UPaperHUD::SetPauseVisible(bool bVisible)
{
    if (UWidget* PauseMenu = GetWidgetFromName(TEXT("PauseMenu")))
    {
        PauseMenu->SetVisibility(bVisible ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
    }
}

void UPaperHUD::NativeDestruct()
{
    if (BoundHealth)
    {
        BoundHealth->OnHealthChanged.RemoveDynamic(this, &UPaperHUD::HandleHealthChanged);
        BoundHealth->OnDied.RemoveDynamic(this, &UPaperHUD::HandleDied);
        BoundHealth = nullptr;
    }

    Super::NativeDestruct();
}

void UPaperHUD::BindToHealthComponent(UHealthComponent* InHealth)
{
    if (!InHealth || BoundHealth == InHealth)
    {
        return;
    }

    if (BoundHealth)
    {
        BoundHealth->OnHealthChanged.RemoveDynamic(this, &UPaperHUD::HandleHealthChanged);
        BoundHealth->OnDied.RemoveDynamic(this, &UPaperHUD::HandleDied);
    }

    BoundHealth = InHealth;
    BoundHealth->OnHealthChanged.AddDynamic(this, &UPaperHUD::HandleHealthChanged);
    BoundHealth->OnDied.AddDynamic(this, &UPaperHUD::HandleDied);

    // Сразу рисуем актуальное значение, не дожидаясь урона
    HandleHealthChanged(BoundHealth->GetCurrentHealth(), BoundHealth->GetMaxHealth());
}

void UPaperHUD::HandleHealthChanged(float NewHealth, float MaxHealth)
{
    if (!HealthBar)
    {
        return;
    }

    const float Percent = MaxHealth > 0.f ? NewHealth / MaxHealth : 0.f;
    HealthBar->SetPercent(Percent);

    const FLinearColor Tint = Percent > 0.5f ? FLinearColor(0.13f, 0.55f, 0.13f)
        : Percent > 0.25f ? FLinearColor(0.8f, 0.62f, 0.05f)
        : FLinearColor(0.75f, 0.12f, 0.12f);
    HealthBar->SetFillColorAndOpacity(Tint);

    if (HealthText)
    {
        HealthText->SetText(FText::Format(
            LOCTEXT("HP", "{0} / {1}"),
            FText::AsNumber(FMath::CeilToInt(NewHealth)),
            FText::AsNumber(FMath::CeilToInt(MaxHealth))));
    }
}

void UPaperHUD::HandleDied(AActor* DeadActor)
{
    if (HealthBar)
    {
        HealthBar->SetPercent(0.f);
    }
}

void UPaperHUD::HandlePauseClicked()
{
    if (APaperPlayerController* PC = Cast<APaperPlayerController>(GetOwningPlayer()))
    {
        PC->TogglePause();
    }
}

void UPaperHUD::RefreshScoreText()
{
    if (ScoreText)
    {
        ScoreText->SetText(FText::Format(
            LOCTEXT("ScoreKits", "Монеты: {0}   Аптечки: {1}"),
            FText::AsNumber(CachedCoins),
            FText::AsNumber(CachedKits)));
    }
}

void UPaperHUD::SetCoins(int32 InCoins)
{
    CachedCoins = InCoins;
    RefreshScoreText();
}

void UPaperHUD::SetKits(int32 InKits)
{
    CachedKits = InKits;
    RefreshScoreText();
}

void UPaperHUD::SetUseItemResult(const FString& Text, bool bSuccess)
{
    if (HealthText)
    {
        HealthText->SetColorAndOpacity(FSlateColor(
            bSuccess ? FLinearColor(0.2f, 0.75f, 0.3f) : FLinearColor(0.85f, 0.2f, 0.2f)));
    }

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 2.5f, bSuccess ? FColor::Green : FColor::Red, Text);
    }
}

#undef LOCTEXT_NAMESPACE