#include "SkillTreeWidget.h"
#include "Kismet/GameplayStatics.h"
#include "ProgressionParticipant.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/VerticalBoxSlot.h"

void USkillTreeWidget::NativeConstruct()
{
    Super::NativeConstruct();
}

void USkillTreeWidget::SetProgressionComponent(UProgressionComponent* InComponent)
{
    ProgressionComponent = InComponent;
}

void USkillTreeWidget::Setup(ECLASS PlayerClass)
{
    if (!ProgressionComponent)
    {
        UE_LOG(LogTemp, Error, TEXT("SkillTreeWidget: ProgressionComponent not set!"));
        return;
    }

    CurrentClass = PlayerClass;
    
    SkillNodeMap.Empty();
    
    if (BranchBox_0) BranchBox_0->ClearChildren();
    if (BranchBox_1) BranchBox_1->ClearChildren();
    if (BranchBox_2) BranchBox_2->ClearChildren();
    
    PopulateBranch(0, BranchBox_0);
    PopulateBranch(1, BranchBox_1);
    PopulateBranch(2, BranchBox_2);
    
    UpdateExperienceDisplay();
}

void USkillTreeWidget::UpdateExperienceDisplay()
{
    if (ExperienceText && ProgressionComponent)
    {
        int32 Exp = ProgressionComponent->GetCurrentExperience();
        ExperienceText->SetText(FText::Format(NSLOCTEXT("SkillTree", "Experience", "Опыт: {0}"), FText::AsNumber(Exp)));
    }
}

void USkillTreeWidget::PopulateBranch(int32 BranchIndex, UVerticalBox* BranchBox)
{
    if (!ProgressionComponent || !BranchBox)
        return;
    
    UProgressionSkillDatabase* Database = ProgressionComponent->GetSkillDatabase();
    if (!Database) return;

    TArray<FSkillInfo> Skills = Database->GetSkillsForClassAndBranch(CurrentClass, BranchIndex);
    const TSet<FName>& Unlocked = ProgressionComponent->GetUnlockedSkills();
    
    TMap<int32, TArray<FSkillInfo>> Tiers;
    for (const FSkillInfo& Skill : Skills)
    {
        Tiers.FindOrAdd(Skill.Tier).Add(Skill);
    }
    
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

            bool bUnlocked = Unlocked.Contains(Skill.SkillID);
            EUnlockError DummyError;
            bool bAvailable = ProgressionComponent->CanUnlockSkill(Skill.SkillID, DummyError);
            Node->SetupNode(Skill, bUnlocked, bAvailable);
            Node->OnHovered.AddDynamic(this, &USkillTreeWidget::OnNodeHovered);
            Node->OnUnhovered.AddDynamic(this, &USkillTreeWidget::OnNodeUnhovered);
            Node->OnClicked.AddDynamic(this, &USkillTreeWidget::OnNodeClicked);
        
            UHorizontalBoxSlot* HSlot = TierBox->AddChildToHorizontalBox(Node);
            if (HSlot)
            {
                HSlot->SetHorizontalAlignment(HAlign_Center);
                HSlot->SetVerticalAlignment(VAlign_Center);
                HSlot->SetPadding(FMargin(5.0f, 0.0f));
            }
            
            SkillNodeMap.Add(Skill.SkillID, Node);
        }
    }
}

void USkillTreeWidget::OnNodeHovered(const FSkillInfo& SkillInfo)
{
    if (SkillTooltipText)
    {
        FString Tooltip = FString::Printf(TEXT("%s\n%s\nCost: %d"), 
            *SkillInfo.Name.ToString(), *SkillInfo.Description.ToString(), SkillInfo.Cost);
        SkillTooltipText->SetText(FText::FromString(Tooltip));
        SkillTooltipText->SetVisibility(ESlateVisibility::Visible);
    }
}

void USkillTreeWidget::OnNodeUnhovered()
{
    if (SkillTooltipText)
    {
        SkillTooltipText->SetVisibility(ESlateVisibility::Hidden);
    }
}

void USkillTreeWidget::OnNodeClicked(FName SkillID)
{
    if (!ProgressionComponent) return;

    EUnlockError Error;
    if (ProgressionComponent->CanUnlockSkill(SkillID, Error))
    {
        if (ProgressionComponent->TryUnlockSkill(SkillID))
        {
            ShowMessage(TEXT("Skill unlocked!"), true);
            Setup(CurrentClass);
        }
    }
    else
    {
        FString Msg;
        switch (Error)
        {
        case EUnlockError::NotEnoughExperience: 
            Msg = TEXT("Недостаточно опыта"); 
            break;
        case EUnlockError::RequiresPreviousSkill: 
            Msg = TEXT("Требуется предыдущий навык"); 
            break;
        case EUnlockError::LockedByRarity: 
            Msg = TEXT("Заблокировано редкостью класса"); 
            break;
        case EUnlockError::AlreadyUnlocked:
            Msg = TEXT("Навык уже разблокирован");
            break;
        default: 
            Msg = TEXT("Ошибка разблокировки");
        }
        ShowMessage(Msg, false);
        
        USkillNodeWidget** Found = SkillNodeMap.Find(SkillID);
        if (Found && *Found)
        {
            (*Found)->FlashError();
        }
    }
}

void USkillTreeWidget::ShowMessage(const FString& Msg, bool bSuccess)
{
    if (MessageText)
    {
        MessageText->SetText(FText::FromString(Msg));
        MessageText->SetColorAndOpacity(bSuccess ? FLinearColor::Green : FLinearColor::Red);
        MessageText->SetVisibility(ESlateVisibility::Visible);
        
        FTimerDelegate TimerDel;
        TimerDel.BindLambda([this]()
        {
            if (MessageText) MessageText->SetVisibility(ESlateVisibility::Hidden);
        });
        GetWorld()->GetTimerManager().SetTimer(MessageTimerHandle, TimerDel, 3.0f, false);
    }
}