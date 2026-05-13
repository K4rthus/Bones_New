#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "DialogueStructs.h"
#include "DialogueManager.generated.h"

class UDialogueSession;
class UDialogueGlobalSubsystem;
class UDialogueLevelSubsystem;

UCLASS()
class BONES_API UDialogueManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	const FDialogueData* GetDialogueData(const FString& DialogueId) const;

	UFUNCTION(BlueprintCallable, Category = "Dialogue")
	UDialogueSession* CreateSession(const FString& DialogueId);

private:
	void LoadAllDialoguesFromDisk();

	TMap<FString, FDialogueData> LoadedDialogues;
};