#include "DialogueSession.h"
#include "DialogueManager.h"
#include "DialogueGlobalSubsystem.h"
#include "DialogueLevelSubsystem.h"
#include "Quests/QuestManager.h"

void UDialogueSession::Initialize(const FString& InDialogueId, UDialogueManager* Manager, UDialogueGlobalSubsystem* GlobalSubsys, UDialogueLevelSubsystem* LevelSubsys)
{
    DialogueId = InDialogueId;
    DialogueManager = Manager;
    GlobalSubsystem = GlobalSubsys;
    LevelSubsystem = LevelSubsys;

    DialogueData = Manager->GetDialogueData(DialogueId);
    if (!DialogueData)
    {
        UE_LOG(LogTemp, Error, TEXT("Initialize: No data found for dialogue %s"), *DialogueId);
        bFinished = true;
        return;
    }
    
    FString StartNodeId = DialogueData->RootNodeId;
    
    if (!DialogueData->FirstVisitFlag.IsEmpty() && !DialogueData->RepeatRootNodeId.IsEmpty())
    {
        bool bFlagSet = false;
        if (DialogueData->bSetFlagsGlobal)
        {
            if (GlobalSubsystem && GlobalSubsystem->GlobalFlags.Contains(DialogueData->FirstVisitFlag))
            {
                bFlagSet = true;
            }
        }
        else
        {
            if (LevelSubsystem && LevelSubsystem->LevelFlags.Contains(DialogueData->FirstVisitFlag))
            {
                bFlagSet = true;
            }
        }

        if (bFlagSet)
        {
            if (DialogueData->NodeIndexMap.Contains(DialogueData->RepeatRootNodeId))
            {
                StartNodeId = DialogueData->RepeatRootNodeId;
            }
            else
            {
                UE_LOG(LogTemp, Warning, TEXT("Initialize: RepeatRootNodeId '%s' not found in dialogue '%s', falling back to RootNodeId"),
                    *DialogueData->RepeatRootNodeId, *DialogueId);
            }
        }
    }
    
    FDialogueState& State = GetActiveState();
    if (!State.CurrentNodeId.IsEmpty() && DialogueData->NodeIndexMap.Contains(State.CurrentNodeId))
    {
        MoveToNode(State.CurrentNodeId);
    }
    else
    {
        MoveToNode(StartNodeId);
    }
}

const FDialogueNode* UDialogueSession::GetCurrentNode() const
{
    if (!DialogueData || CurrentNodeIndex < 0 || CurrentNodeIndex >= DialogueData->Nodes.Num())
    {
        return nullptr;
    }
    return &DialogueData->Nodes[CurrentNodeIndex];
}

FString UDialogueSession::GetCurrentNPCText() const
{
    const FDialogueNode* Node = GetCurrentNode();
    if (!Node)
    {
        UE_LOG(LogTemp, Error, TEXT("GetCurrentNPCText: Current node is invalid for dialogue %s"), *DialogueId);
        return TEXT("[ERROR]");
    }
    return Node->NPCText;
}

TArray<FDialogueOption> UDialogueSession::GetAvailableOptions() const
{
    TArray<FDialogueOption> Result;
    const FDialogueNode* Node = GetCurrentNode();
    if (!Node) return Result;

    TSet<FString> EffectiveFlags = GetActiveFlags();
    
    if (DialogueManager)
    {
        if (UQuestManager* QM = DialogueManager->GetGameInstance()->GetSubsystem<UQuestManager>())
        {
            TArray<FQuestProgress> ActiveQuests = QM->GetActiveQuests();
            for (const FQuestProgress& Prog : ActiveQuests)
            {
                if (!Prog.bReadyToTurnIn) continue;
                const FQuestData* Data = QM->GetQuestData(Prog.QuestID);
                if (Data && Data->TurnInDialogueID == DialogueId)
                {
                    EffectiveFlags.Add(FString::Printf(TEXT("quest_ready_%s"), *Prog.QuestID));
                }
            }
        }
    }
    
    for (const FDialogueOption& Opt : Node->Options)
    {
        bool bRequirementsMet = true;
        for (const FString& Flag : Opt.RequiredFlags)
        {
            if (!EffectiveFlags.Contains(Flag))
            {
                bRequirementsMet = false;
                break;
            }
        }
        if (!bRequirementsMet) continue;

        bool bForbiddenActive = false;
        for (const FString& Flag : Opt.ForbiddenFlags)
        {
            if (EffectiveFlags.Contains(Flag))
            {
                bForbiddenActive = true;
                break;
            }
        }
        if (bForbiddenActive) continue;

        Result.Add(Opt);
    }
    return Result;
}

bool UDialogueSession::SelectOption(int32 OptionIndex)
{
    const FDialogueNode* Node = GetCurrentNode();
    if (!Node) return false;

    TArray<FDialogueOption> Available = GetAvailableOptions();
    if (!Available.IsValidIndex(OptionIndex)) return false;

    const FDialogueOption& Chosen = Available[OptionIndex];

    SetFlags(Chosen.SetFlagsOnSelect);
    
    if (!Chosen.QuestStartID.IsEmpty())
    {
        if (DialogueManager)
        {
            if (UQuestManager* QM = DialogueManager->GetGameInstance()->GetSubsystem<UQuestManager>())
            {
                QM->StartQuest(Chosen.QuestStartID);
            }
        }
    }
    if (!Chosen.QuestCompleteID.IsEmpty())
    {
        if (DialogueManager)
        {
            if (UQuestManager* QM = DialogueManager->GetGameInstance()->GetSubsystem<UQuestManager>())
            {
                QM->TryTurnInQuest(Chosen.QuestCompleteID, DialogueId);
            }
        }
    }

    FDialogueState& State = GetActiveState();
    State.ChosenOptionIds.Add(Chosen.OptionText);

    if (Chosen.bCanBeTerminal || Chosen.NextNodeId.IsEmpty())
    {
        bFinished = true;
        State.CurrentNodeId.Empty();
        return true;
    }

    MoveToNode(Chosen.NextNodeId);
    State.CurrentNodeId = Chosen.NextNodeId;
    return true;
}

void UDialogueSession::ResetToRoot()
{
    if (!DialogueData) return;
    MoveToNode(DialogueData->RootNodeId);
    bFinished = false;
    FDialogueState& State = GetActiveState();
    State.CurrentNodeId = DialogueData->RootNodeId;
    State.ChosenOptionIds.Empty();
}

void UDialogueSession::MoveToNode(const FString& NodeId)
{
    if (!DialogueData)
    {
        bFinished = true;
        return;
    }

    const int32* IndexPtr = DialogueData->NodeIndexMap.Find(NodeId);
    if (!IndexPtr)
    {
        UE_LOG(LogTemp, Error, TEXT("MoveToNode: Node '%s' not found in dialogue %s"), *NodeId, *DialogueId);
        bFinished = true;
        CurrentNodeIndex = INDEX_NONE;
        return;
    }
    CurrentNodeIndex = *IndexPtr;
    bFinished = false;
}

TSet<FString>& UDialogueSession::GetActiveFlags() const
{
    if (DialogueData && DialogueData->bSetFlagsGlobal)
    {
        check(GlobalSubsystem);
        return GlobalSubsystem->GlobalFlags;
    }
    else
    {
        check(LevelSubsystem);
        return LevelSubsystem->LevelFlags;
    }
}

FDialogueState& UDialogueSession::GetActiveState() const
{
    if (DialogueData && DialogueData->bSetFlagsGlobal)
    {
        check(GlobalSubsystem);
        return GlobalSubsystem->DialogueStates.FindOrAdd(DialogueId);
    }
    else
    {
        check(LevelSubsystem);
        return LevelSubsystem->LevelDialogueStates.FindOrAdd(DialogueId);
    }
}

void UDialogueSession::SetFlags(const TArray<FString>& FlagsToSet)
{
    TSet<FString>& ActiveFlags = GetActiveFlags();
    for (const FString& Flag : FlagsToSet)
    {
        ActiveFlags.Add(Flag);
    }
}