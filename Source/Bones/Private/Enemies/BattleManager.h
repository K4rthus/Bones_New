// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enemy.h"
#include "ESquadStates.h"
#include "GameFramework/Actor.h"
#include "BattleManager.generated.h"

UCLASS()
class BONES_API ABattleManager : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ABattleManager();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	void OnBattleStarted();
	
	void OnBattleEnd();
	
	void OnSearchingEnd();
	
	void AddUnit(AEnemyCharacter* unit);
	
	void FindUnits(FVector Location);
	
	void OnEnemySpottingPlayer(AEnemyCharacter* Unit, bool bIsSpotting);
	
	void ClearBattleTimer();
	void ClearSearchTimer();
	
	void StartBattleEndTimer();
	void StartSearchEndTimer();
	
	void OnUnitDestroyed(AEnemyCharacter* Unit);
private:
	UPROPERTY()
	TArray<AEnemyCharacter*> Units;
	UPROPERTY()
	TSet<AEnemyCharacter*> CurrentlySeeing;
	
	FTimerHandle BattleTimer;
	FTimerHandle SearchTimer;
	
	ESquadState CurrentBattleState;
	float WaitDuration;
	TArray<TSubclassOf<AEnemyCharacter>> AvailableEnemies;
	float FindAnotherRadius = 1000;
	int NumOfSpottingUnits = 0;
};
