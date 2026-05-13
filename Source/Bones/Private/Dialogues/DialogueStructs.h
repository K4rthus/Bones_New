#pragma once

#include "CoreMinimal.h"
#include "DialogueStructs.generated.h"

USTRUCT(BlueprintType)
struct FDialogueOption
{
	GENERATED_BODY()

	UPROPERTY()
	FString OptionText;

	UPROPERTY()
	FString NextNodeId;

	UPROPERTY()
	TArray<FString> RequiredFlags;

	UPROPERTY()
	TArray<FString> ForbiddenFlags;

	UPROPERTY()
	TArray<FString> SetFlagsOnSelect;

	UPROPERTY()
	bool bCanBeTerminal = false;
	
	UPROPERTY()
	FString QuestStartID;

	UPROPERTY()
	FString QuestCompleteID;
};

USTRUCT(BlueprintType)
struct FDialogueNode
{
	GENERATED_BODY()

	UPROPERTY()
	FString NodeId;

	UPROPERTY()
	FString NPCText;

	UPROPERTY()
	TArray<FDialogueOption> Options;
};

USTRUCT(BlueprintType)
struct FDialogueData
{
	GENERATED_BODY()

	UPROPERTY()
	FString DialogueId;

	UPROPERTY()
	FString RootNodeId;
	
	UPROPERTY()
	FString RepeatRootNodeId;
	
	UPROPERTY()
	FString FirstVisitFlag;

	UPROPERTY()
	bool bSetFlagsGlobal = false;

	UPROPERTY()
	TArray<FDialogueNode> Nodes;
	
	TMap<FString, int32> NodeIndexMap;
};

USTRUCT(BlueprintType)
struct FDialogueState
{
	GENERATED_BODY()

	UPROPERTY()
	FString CurrentNodeId;

	UPROPERTY()
	TArray<FString> ChosenOptionIds;
};