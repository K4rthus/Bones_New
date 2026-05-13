#include "QuestTrackerWidget.h"
#include "QuestManager.h"
#include "Components/VerticalBox.h"
#include "Components/TextBlock.h"
#include "Styling/CoreStyle.h"

void UQuestTrackerWidget::NativeConstruct()
{
    Super::NativeConstruct();
}

void UQuestTrackerWidget::NativeDestruct()
{
    if (GetWorld())
        GetWorld()->GetTimerManager().ClearTimer(RefreshTimerHandle);
    Super::NativeDestruct();
}

void UQuestTrackerWidget::Init(UQuestManager* InQuestManager)
{
    QuestManager = InQuestManager;
    if (QuestManager && GetWorld())
    {
        RefreshAll();
        GetWorld()->GetTimerManager().SetTimer(RefreshTimerHandle, this, &UQuestTrackerWidget::RefreshAll, 1.0f, true);
    }
}

void UQuestTrackerWidget::RefreshAll()
{
    if (!QuestsContainer || !QuestManager)
        return;

    QuestsContainer->ClearChildren();

    TArray<FQuestProgress> ActiveQuests = QuestManager->GetActiveQuests();
    FSlateFontInfo Font = FCoreStyle::GetDefaultFontStyle("Regular", 18);

    for (const FQuestProgress& Progress : ActiveQuests)
    {
        const FQuestData* Data = QuestManager->GetQuestData(Progress.QuestID);
        if (!Data) continue;

        FString QuestText;
        
        if (Progress.bReadyToTurnIn && !Data->TurnInText.IsEmpty())
        {
            QuestText = FString::Printf(TEXT("%s: %s"), *Data->Title, *Data->TurnInText);
        }
        else
        {
            QuestText = Data->Title + TEXT(":");
            for (int32 i = 0; i < Data->Objectives.Num(); ++i)
            {
                const FQuestObjective& Obj = Data->Objectives[i];
                int32 Current = Progress.ObjectiveProgress[i];
                int32 Required = Obj.RequiredCount;
                QuestText += FString::Printf(TEXT("\n• %s: %d/%d"), *Obj.TargetID, Current, Required);
            }
        }
        
        UTextBlock* TextBlock = NewObject<UTextBlock>(this);
        TextBlock->SetText(FText::FromString(QuestText));
        TextBlock->SetFont(Font);
        TextBlock->SetColorAndOpacity(FSlateColor(FLinearColor::White));
        QuestsContainer->AddChildToVerticalBox(TextBlock);
    }
}