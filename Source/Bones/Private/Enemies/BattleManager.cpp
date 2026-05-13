// Fill out your copyright notice in the Description page of Project Settings.

#include "BattleManager.h"
#include "Engine/OverlapResult.h"


// Sets default values
ABattleManager::ABattleManager()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void ABattleManager::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABattleManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ABattleManager::OnBattleStarted()
{
	for (int i = 0; i < Units.Num(); i++)
	{
		if (Units[i])
		{
			Units[i]->OnSquadStateChanged(ESquadState::InBattle);
		}
	}
}

void ABattleManager::OnBattleEnd()
{
	for (int i = 0; i < Units.Num(); i++)
	{
		if (Units[i])
		{
			Units[i]->StartSearchingPlayer();
		}
	}
	StartSearchEndTimer();
}

void ABattleManager::OnSearchingEnd()
{
	for (int i = 0; i < Units.Num(); i++)
	{
		if (Units[i])
		{
			Units[i]->EndSearchingPlayer();
		}
	}
}

void ABattleManager::AddUnit(AEnemyCharacter* unit)
{
	if (!Units.Contains(unit))
	{
		Units.Add(unit);
	}
}

void ABattleManager::FindUnits(FVector Location)
{
	TSet<AEnemyCharacter*> Result;
	TArray<AActor*> FoundActors;
	FCollisionShape Sphere = FCollisionShape::MakeSphere(FindAnotherRadius);
	TArray<FOverlapResult> Overlaps;
	GetWorld()->OverlapMultiByChannel(Overlaps, Location, FQuat::Identity, ECC_GameTraceChannel1, Sphere);
	
	for (const auto& Overlap : Overlaps)
	{
		if (AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(Overlap.GetActor()))
		{
			Result.Add(Enemy);
		}
	}
	int Counter = 0;
	for (const auto& Enemy : Result)
	{
		if (Enemy->OnPlayerSpotted())
		{
			Counter++;
		}
	}
	
	if (Counter == 0)
	{
		OnBattleStarted();
	}
}

void ABattleManager::OnEnemySpottingPlayer(AEnemyCharacter* Unit, bool bIsSpotting)
{
	if (bIsSpotting)
	{
		if (CurrentlySeeing.Find(Unit) == nullptr)
		{
			CurrentlySeeing.Add(Unit);
		}
		ClearBattleTimer();
	}
	else
	{
		CurrentlySeeing.Remove(Unit);
	}
	
	if (CurrentlySeeing.Num() == 0)
	{
		StartBattleEndTimer();
	}
}

void ABattleManager::StartBattleEndTimer()
{
	GetWorld()->GetTimerManager().SetTimer(BattleTimer, this, &ABattleManager::OnBattleEnd, 7, false);
}

void ABattleManager::StartSearchEndTimer()
{
	GetWorld()->GetTimerManager().SetTimer(SearchTimer, this, &ABattleManager::OnSearchingEnd, 7, false);
}

void ABattleManager::ClearBattleTimer()
{
	if (BattleTimer.IsValid())
	{
		GetWorld()->GetTimerManager().ClearTimer(BattleTimer);
		BattleTimer.Invalidate();
	}
}
void ABattleManager::ClearSearchTimer()
{
	if (SearchTimer.IsValid())
	{
		GetWorld()->GetTimerManager().ClearTimer(SearchTimer);
		SearchTimer.Invalidate();
	}
}

void ABattleManager::OnUnitDestroyed(AEnemyCharacter* Unit)
{
	
	if (!IsValid(Unit))
	{
		return;
	}
	if (Units.Contains(Unit))
	{
		Units.Remove(Unit);
	}
	
	if (CurrentlySeeing.Contains(Unit))
	{
		OnEnemySpottingPlayer(Unit, false);
	}
}
