#include "PreviewSkillTreeWidget.h"
#include "ProgressionSkillData.h"
#include "SkillNodeWidget.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/VerticalBoxSlot.h"

void UPreviewSkillTreeWidget::SetupPreview(ECLASS InClass, ERARITY InRarity)
{
    CurrentClass = InClass;
    CurrentRarity = InRarity;
    
    if (ExperienceText) ExperienceText->SetVisibility(ESlateVisibility::Collapsed);
    if (MessageText) MessageText->SetVisibility(ESlateVisibility::Collapsed);
    
    if (BranchBox_0) BranchBox_0->ClearChildren();
    if (BranchBox_1) BranchBox_1->ClearChildren();
    if (BranchBox_2) BranchBox_2->ClearChildren();

    if (!PreviewSkillDatabase) return;

    PopulateBranchPreview(0, BranchBox_0);
    PopulateBranchPreview(1, BranchBox_1);
    PopulateBranchPreview(2, BranchBox_2);
}

void UPreviewSkillTreeWidget::PopulateBranchPreview(int32 BranchIndex, UVerticalBox* BranchBox)
{
    if (!BranchBox || !PreviewSkillDatabase) return;

    TArray<FSkillInfo> Skills = PreviewSkillDatabase->GetSkillsForClassAndBranch(CurrentClass, BranchIndex);
    
    TMap<int32, TArray<FSkillInfo>> Tiers;
    for (const FSkillInfo& Skill : Skills)
    {
        Tiers.FindOrAdd(Skill.Tier).Add(Skill);
    }

    auto GetTierColor = [](int32 Tier) -> FLinearColor
    {
        switch (Tier)
        {
        case 1: return FLinearColor::Gray;
        case 2: return FLinearColor(0.0f, 0.0f, 1.0f);
        case 3: return FLinearColor(0.5f, 0.0f, 0.5f);
        case 4: return FLinearColor(1.0f, 0.84f, 0.0f);
        default: return FLinearColor::Gray;
        }
    };

    for (int32 Tier = 4; Tier >= 0; --Tier)
    {
        if (!Tiers.Contains(Tier)) continue;

        UHorizontalBox* TierBox = NewObject<UHorizontalBox>(this);
        if (!TierBox) continue;

        UVerticalBoxSlot* VSlot = BranchBox->AddChildToVerticalBox(TierBox);
        if (VSlot)
        {
            VSlot->SetHorizontalAlignment(HAlign_Center);
            VSlot->SetPadding(FMargin(5.0f, 5.0f));
        }

        for (const FSkillInfo& Skill : Tiers[Tier])
        {
            USkillNodeWidget* Node = CreateWidget<USkillNodeWidget>(GetWorld(), SkillNodeWidgetClass);
            if (!Node) continue;
            
            Node->SetupNode(Skill, false, false);
            Node->SetColor(GetTierColor(Skill.Tier), 1.0f);
            
            Node->OnHovered.AddDynamic(this, &USkillTreeWidget::OnNodeHovered);
            Node->OnUnhovered.AddDynamic(this, &USkillTreeWidget::OnNodeUnhovered);

            UHorizontalBoxSlot* HSlot = TierBox->AddChildToHorizontalBox(Node);
            if (HSlot)
            {
                HSlot->SetHorizontalAlignment(HAlign_Center);
                HSlot->SetVerticalAlignment(VAlign_Center);
                HSlot->SetPadding(FMargin(5.0f, 0.0f));
            }
        }
    }
}