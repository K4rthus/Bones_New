#pragma once
#include "CoreMinimal.h"
#include "ESquadStates.generated.h"

UENUM(BlueprintType)
enum ESquadState : int8
{
	InPatrol,
	OnPoint,
	InLookingPlayer,
	InBattle,
	ReturningAfterBattle
};
