#include "DialogueGlobalSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "DialogueSaveGame.h"
#include "Quests/QuestGlobalSubsystem.h"

static const FString GlobalSaveSlot = TEXT("DialogueGlobalSave");

void UDialogueGlobalSubsystem::LoadGlobalState()
{
	if (UDialogueSaveGame* SaveObj = Cast<UDialogueSaveGame>(
		UGameplayStatics::LoadGameFromSlot(GlobalSaveSlot, 0)))
	{
		GlobalFlags = SaveObj->GlobalFlags;
		DialogueStates = SaveObj->DialogueStates;
		
		if (UQuestGlobalSubsystem* QuestGS =
			GetGameInstance()->GetSubsystem<UQuestGlobalSubsystem>())
		{
			QuestGS->LoadProgress(SaveObj);
		}
	}
}

void UDialogueGlobalSubsystem::SaveGlobalState()
{
	UDialogueSaveGame* SaveObj = Cast<UDialogueSaveGame>(
		UGameplayStatics::CreateSaveGameObject(UDialogueSaveGame::StaticClass()));
	if (SaveObj)
	{
		SaveObj->GlobalFlags = GlobalFlags;
		SaveObj->DialogueStates = DialogueStates;
		
		if (UQuestGlobalSubsystem* QuestGS =
			GetGameInstance()->GetSubsystem<UQuestGlobalSubsystem>())
		{
			QuestGS->SaveProgress(SaveObj);
		}

		UGameplayStatics::SaveGameToSlot(SaveObj, GlobalSaveSlot, 0);
	}
}

void UDialogueGlobalSubsystem::ResetGlobalState()
{
	GlobalFlags.Empty();
	DialogueStates.Empty();
	if (auto* QuestGS = GetGameInstance()->GetSubsystem<UQuestGlobalSubsystem>())
	{
		QuestGS->GlobalQuestProgress.Empty();
	}
}