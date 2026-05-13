#include "QuestGlobalSubsystem.h"
#include "Dialogues/DialogueSaveGame.h"

void UQuestGlobalSubsystem::LoadProgress(UDialogueSaveGame* SaveGame)
{
	if (SaveGame)
	{
		GlobalQuestProgress = SaveGame->GlobalQuestProgress;
	}
}

void UQuestGlobalSubsystem::SaveProgress(UDialogueSaveGame* SaveGame)
{
	if (SaveGame)
	{
		SaveGame->GlobalQuestProgress = GlobalQuestProgress;
	}
}