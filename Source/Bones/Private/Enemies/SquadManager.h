#pragma once
#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "TimerManager.h"
#include "ESquadStates.h"
#include "SquadManager.generated.h"

class APatrolmanager;
class AEnemyCharacter;

UCLASS()
class ASquadManager : public AActor
{
	GENERATED_BODY()
    
public:
	ASquadManager();

public:
	void Initialize(APatrolmanager* PatrolManager, float WaitDuration, TArray<TSubclassOf<AEnemyCharacter>> AvailableEnemies, float PatrolRadius);

	void StartPatrol();
	void OnUnitArrived(class AEnemyCharacter* Unit);
	void OnUnitDied(class AEnemyCharacter* Unit);
	void OnEnemySpotted(class APlayerCharacter* Player);
	
	
	void OnUnitDestroyed(AEnemyCharacter* Unit);
	
	void CancelTimer();
	void ClearArrivedUnits();

private:
	FTimerHandle PatrolTImer;
    
	void OnWaitTimerFinished();

	void ChooseNextPatrolPoint();
	void MoveAllUnitsToCurrentPatrolPoint();
	void OnAllUnitsOnPoint();
	void ChangeSquadState(ESquadState NewSquadState);
	
	void SpawnUnits();

	TArray<AEnemyCharacter*> Units;
	int32 CurrentPatrolPointIndex;
	int32 CurrentUnitNumber = 4;
	int32 CurrentArrivedUnitNumber;
	APatrolmanager* PatrolManager;
	ESquadState CurrentSquadState;
	float WaitDuration;
	TArray<TSubclassOf<AEnemyCharacter>> AvailableEnemies;
	float PatrolRadius;
};
