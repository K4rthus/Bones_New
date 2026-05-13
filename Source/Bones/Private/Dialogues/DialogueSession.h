#pragma once

#include "CoreMinimal.h"
#include "DialogueStructs.h"
#include "DialogueSession.generated.h"

class UDialogueManager;
class UDialogueGlobalSubsystem;
class UDialogueLevelSubsystem;

UCLASS()
class BONES_API UDialogueSession : public UObject
{
	GENERATED_BODY()

public:
	void Initialize(const FString& InDialogueId, UDialogueManager* Manager, UDialogueGlobalSubsystem* GlobalSubsys, UDialogueLevelSubsystem* LevelSubsys);

	FString GetCurrentNPCText() const;

	TArray<FDialogueOption> GetAvailableOptions() const;

	bool SelectOption(int32 OptionIndex);

	bool IsDialogueFinished() const { return bFinished; }

	void ResetToRoot();

private:
	FString DialogueId;
	const FDialogueData* DialogueData = nullptr;
	int32 CurrentNodeIndex = INDEX_NONE;
	bool bFinished = false;

	UPROPERTY()
	UDialogueManager* DialogueManager;

	UPROPERTY()
	UDialogueGlobalSubsystem* GlobalSubsystem;

	UPROPERTY()
	UDialogueLevelSubsystem* LevelSubsystem;

	const FDialogueNode* GetCurrentNode() const;
	TSet<FString>& GetActiveFlags() const;
	FDialogueState& GetActiveState() const;
	void SetFlags(const TArray<FString>& FlagsToSet);
	void MoveToNode(const FString& NodeId);
};