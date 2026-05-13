#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "QuestStructs.h"
#include "QuestLevelSubsystem.generated.h"

UCLASS()
class BONES_API UQuestLevelSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TMap<FString, FQuestProgress> LevelQuestProgress;
};