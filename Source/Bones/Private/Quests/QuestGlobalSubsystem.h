#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "QuestStructs.h"
#include "QuestGlobalSubsystem.generated.h"

UCLASS()
class BONES_API UQuestGlobalSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TMap<FString, FQuestProgress> GlobalQuestProgress;

	void LoadProgress(class UDialogueSaveGame* SaveGame);
	void SaveProgress(class UDialogueSaveGame* SaveGame);
};