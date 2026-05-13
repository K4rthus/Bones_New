#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubSystem.h"
#include "DialogueStructs.h"
#include "DialogueLevelSubsystem.generated.h"

UCLASS()
class UDialogueLevelSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
	
public:
	TSet<FString> LevelFlags;
	
	TMap<FString, FDialogueState> LevelDialogueStates;
};