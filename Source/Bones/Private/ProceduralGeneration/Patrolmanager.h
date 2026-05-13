// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PatrolPoint.h"
#include "Enemies/Enemy.h"
#include "GameFramework/Actor.h"
#include "PoI/PointOfInterest.h"
#include "Enemies/Enemy.h"
#include "Patrolmanager.generated.h"

UCLASS()
class BONES_API APatrolmanager : public AActor
{
	GENERATED_BODY()

private:
	UPROPERTY()
	TArray<APointOfInterest*> POIs;
	
	FBox LandscapeBox;
	
	UPROPERTY()
	TArray<APatrolPoint*> PatrolPoints;
	
	TArray<bool> abCanChoosePoint;
	
	UPROPERTY()
	TArray<ASquadManager*> Squads;
	
	void InitializeSquads();
	
public:
	//APatrolmanager(TArray<APointOfInterest*> POIs, FBox Box): POIs(POIs), LandscapeBox(Box) {};
	APatrolmanager() = default;
	
	void Initialize(TArray<APointOfInterest*> POIs, FBox Box, TSubclassOf<APatrolPoint> PatrolPointClass, TArray<TSubclassOf<AEnemyCharacter>> AvailableEnemies);
	
	void GeneratePatrolPoints();
	
	void SetVariables(TArray<APointOfInterest*> pois, FBox Box);
	
	int32 GetRandomPoint();
	void ClearPatrolPoint(int32 point);
	
	FVector GetPatrolPoint(int32 point) { return PatrolPoints[point]->GetActorLocation(); };

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Debug")
	bool bIsDebug = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Debug")
	TArray<APatrolPoint*> PatrolPointsDebug;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite) 
	int32 PatrolPointsNum = 25;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Patrol")
	float PatrolRadius = 300.0f;
	
	UPROPERTY(EditAnywhere, Category = "Patrol")
	TSubclassOf<APatrolPoint> PatrolPointClass;
	
	UPROPERTY(EditAnywhere, Category = "Patrol")
	float WaitDuration = 10;
	
	UPROPERTY(EditAnywhere, Category = "Patrol")
	int32 SquadNumber = 1;
	
	UPROPERTY(EditAnywhere, Category = "Patrol")
	TArray<TSubclassOf<AEnemyCharacter>> AvailableEnemies;
};
