#include "SkillNodeWidget.h"
#include "Engine/World.h"
#include "TimerManager.h"

void USkillNodeWidget::NativeConstruct()
{
    Super::NativeConstruct();

    if (SkillButton)
    {
        SkillButton->OnHovered.AddDynamic(this, &USkillNodeWidget::OnButtonHovered);
        SkillButton->OnUnhovered.AddDynamic(this, &USkillNodeWidget::OnButtonUnhovered);
        SkillButton->OnClicked.AddDynamic(this, &USkillNodeWidget::OnButtonPressed);
    }
}

void USkillNodeWidget::SetupNode(const FSkillInfo& InSkillInfo, bool bInUnlocked, bool bInAvailable)
{
    SkillInfo = InSkillInfo;
    bIsUnlocked = bInUnlocked;
    bAvailableState = bInAvailable;

    if (SkillNameText) SkillNameText->SetText(InSkillInfo.Name);
    if (CostText) CostText->SetText(FText::AsNumber(InSkillInfo.Cost));

    if (bIsUnlocked)
    {
        SkillButton->SetBackgroundColor(FLinearColor::Green);
        SkillButton->SetIsEnabled(false);
        SkillButton->SetRenderOpacity(1.0f);
        NormalColor = FLinearColor::Green;
        NormalOpacity = 1.0f;
    }
    else if (!bInAvailable)
    {
        SkillButton->SetBackgroundColor(FLinearColor::Gray);
        SkillButton->SetIsEnabled(true);
        SkillButton->SetRenderOpacity(0.5f);
        NormalColor = FLinearColor::Gray;
        NormalOpacity = 0.5f;
    }
    else
    {
        SkillButton->SetBackgroundColor(FLinearColor::White);
        SkillButton->SetIsEnabled(true);
        SkillButton->SetRenderOpacity(1.0f);
        NormalColor = FLinearColor::White;
        NormalOpacity = 1.0f;
    }
}

void USkillNodeWidget::OnButtonHovered()
{
    OnHovered.Broadcast(SkillInfo);
}

void USkillNodeWidget::OnButtonUnhovered()
{
    OnUnhovered.Broadcast();
}

void USkillNodeWidget::OnButtonPressed()
{
    if (bIsUnlocked) return;
    OnClicked.Broadcast(SkillInfo.SkillID);
}

void USkillNodeWidget::FlashError()
{
    if (!SkillButton) return;
    
    SkillButton->SetBackgroundColor(FLinearColor::Red);
    SkillButton->SetRenderOpacity(1.0f);

    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(FlashTimerHandle);
        FTimerDelegate Delegate;
        Delegate.BindLambda([this]()
        {
            if (SkillButton)
            {
                SkillButton->SetBackgroundColor(NormalColor);
                SkillButton->SetRenderOpacity(NormalOpacity);
            }
        });
        World->GetTimerManager().SetTimer(FlashTimerHandle, Delegate, 0.3f, false);
    }
}

void USkillNodeWidget::SetColor(FLinearColor InColor, float InOpacity)
{
    if (SkillButton)
    {
        SkillButton->SetBackgroundColor(InColor);
        SkillButton->SetRenderOpacity(InOpacity);
    }
}

void USkillNodeWidget::SetInteractive(bool bInteractive)
{
    if (SkillButton)
    {
        SkillButton->SetIsEnabled(bInteractive);
    }
}