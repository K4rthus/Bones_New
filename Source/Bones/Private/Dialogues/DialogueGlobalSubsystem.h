#pragma once

#include "CoreMinimal.h"
#include "SubSystems/GameInstanceSubsystem.h"
#include "DialogueStructs.h"
#include "DialogueGlobalSubsystem.generated.h"

UCLASS()
class UDialogueGlobalSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	TSet<FString> GlobalFlags;
	
	TMap<FString, FDialogueState> DialogueStates;
	
	void LoadGlobalState();
	void SaveGlobalState();
	
	UFUNCTION(BlueprintCallable)
	void ResetGlobalState();
	
private:
	class UDialogueSaveGame* LoadSaveGame();
	void WriteSaveGame(UDialogueSaveGame* SaveGameObject);
};
