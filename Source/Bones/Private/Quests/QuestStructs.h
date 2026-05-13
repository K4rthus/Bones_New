#pragma once

#include "CoreMinimal.h"
#include "QuestStructs.generated.h"

UENUM(BlueprintType)
enum class EQuestObjectiveType : uint8
{
	None,
	Kill,
	Collect,
	TalkTo
};

USTRUCT(BlueprintType)
struct FQuestObjective
{
	GENERATED_BODY()
	
	UPROPERTY()
	EQuestObjectiveType Type =  EQuestObjectiveType::None;
	
	UPROPERTY()
	FString TargetID;
	
	UPROPERTY()
	int32 RequiredCount = 0;
};

USTRUCT(BlueprintType)
struct FQuestData
{
	GENERATED_BODY()
	
	UPROPERTY()
	FString QuestID;
	
	UPROPERTY()
	FString Title;
	
	UPROPERTY()
	bool bGlobal = false;
	
	UPROPERTY()
	int32 ExpReward = 0;
	
	UPROPERTY()
	TArray<FQuestObjective> Objectives;
	
	UPROPERTY()
	FString TurnInText;
	
	UPROPERTY()
	FString TurnInDialogueID;
	
	UPROPERTY()
	TArray<FString> KeyReward;
};

USTRUCT(BlueprintType)
struct FQuestProgress
{
	GENERATED_BODY()
	
	UPROPERTY()
	FString QuestID;
	
	UPROPERTY()
	TArray<int32> ObjectiveProgress;
	
	UPROPERTY()
	bool bCompleted = false;
	
	UPROPERTY()
	bool bReadyToTurnIn = false;
	
	UPROPERTY()
	FString TurnInDialogueID;
	
	void Init(const FQuestData& Data)
	{
		QuestID = Data.QuestID;
		ObjectiveProgress.SetNumZeroed(Data.Objectives.Num());
		bCompleted = false;
		bReadyToTurnIn = false;
		TurnInDialogueID = Data.TurnInDialogueID;
	}
};
