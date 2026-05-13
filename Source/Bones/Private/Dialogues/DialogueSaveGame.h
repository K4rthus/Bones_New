#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "DialogueStructs.h"
#include "Quests/QuestStructs.h"
#include "DialogueSaveGame.generated.h"

UCLASS()
class UDialogueSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TSet<FString> GlobalFlags;

	UPROPERTY()
	TMap<FString, FDialogueState> DialogueStates;
	
	UPROPERTY()
	TMap<FString, FQuestProgress> GlobalQuestProgress;
};