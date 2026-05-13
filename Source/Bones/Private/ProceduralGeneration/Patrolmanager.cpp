// Fill out your copyright notice in the Description page of Project Settings.

#include "Patrolmanager.h"
#include "PatrolPoint.h"
#include "Enemies/SquadManager.h"
#include "PoI/PointOfInterest.h"

// Called when the game starts or when spawned
void APatrolmanager::BeginPlay()
{
	Super::BeginPlay();
	
	if (bIsDebug)
	{
		for (int i = 0; i < PatrolPointsDebug.Num(); i++)
		{
			PatrolPoints.Add(PatrolPointsDebug[i]);
			abCanChoosePoint.Add(true);
		}
		PatrolPointsNum = PatrolPoints.Num();
		
	}
	
	InitializeSquads();
}

void APatrolmanager::Initialize(TArray<APointOfInterest*> pois, FBox Box, TSubclassOf<APatrolPoint> patrolPointClass, TArray<TSubclassOf<AEnemyCharacter>> availableEnemies)
{
	POIs = pois; 
	LandscapeBox = Box;
	PatrolPointClass = patrolPointClass;
	
	AvailableEnemies = availableEnemies;
	
	
	GeneratePatrolPoints();
}

void APatrolmanager::SetVariables(TArray<APointOfInterest*> pois, FBox Box)
{
	POIs = pois; 
	LandscapeBox = Box;
}

// Called every frame
void APatrolmanager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void APatrolmanager::GeneratePatrolPoints()
{
	int counter = 0;
	
	PatrolPoints.Reserve(PatrolPointsNum);
	abCanChoosePoint.Reserve(PatrolPointsNum);
	
	for (int i = 0; i < PatrolPoints.Num(); i++)
	{
		abCanChoosePoint.Add(true);
	}
	
	while (counter < PatrolPointsNum)
	{
		FVector newPoint = FMath::RandPointInBox(LandscapeBox);
		
		FVector TraceStart = newPoint - FVector(0, 0, 10000);
		FVector TraceEnd = newPoint + FVector(0, 0, 10000);
		
		FHitResult hitResult;
		FCollisionQueryParams queryParams;
		queryParams.bTraceComplex = true;
		queryParams.AddIgnoredActor(this);
		
		bool hit = GetWorld()->LineTraceSingleByChannel(
			hitResult,
			TraceStart,
			TraceEnd,
			ECC_WorldStatic,
			queryParams);
		
		if (hit)
		{
			newPoint = hitResult.Location;
		}
		else
		{
			continue;
		}
		
		bool bCanBeSpawned = true;
		for (int i = 0; i < POIs.Num(); i++)
		{
			FVector disVector = POIs[i]->GetActorLocation() - newPoint;
			float dis = disVector.Length();
			if (dis < PatrolRadius)
			{
				bCanBeSpawned = false;
			}
		}
		
		for (int i = 0; i < PatrolPoints.Num(); i++)
		{
			FVector disVector = PatrolPoints[i]->GetActorLocation() - newPoint;
			float dis = disVector.Length();
			if (dis < PatrolRadius)
			{
				bCanBeSpawned = false;
			}
		}
		
		UE_LOG(LogTemp, Log, TEXT("Попытка генерации на %f %f %f, bCanBeSpawned=%d"), newPoint.X, newPoint.Y, newPoint.Z, bCanBeSpawned);
		
		if (bCanBeSpawned)
		{
			DrawDebugSphere(GetWorld(), newPoint, 20, 20, FColor::Red, false, 100);
			counter++;
			FActorSpawnParameters Params;
			APatrolPoint* pp = GetWorld()->SpawnActor<APatrolPoint>(PatrolPointClass, newPoint, FRotator::ZeroRotator, Params);
			
			PatrolPoints.Add(pp);
			
			UE_LOG(LogTemp, Log, TEXT("Точка %d сгенерирована, координаты %s"), counter, *newPoint.ToString());
		}
	}
}

int32 APatrolmanager::GetRandomPoint()
{
	int32 NumPoints = PatrolPoints.Num();
	if (NumPoints == 0)
	{
		UE_LOG(LogTemp, Error, TEXT("GetRandomPoint: No patrol points!"));
		return INDEX_NONE;
	}
	int32 result = FMath::RandRange(0, NumPoints - 1);
	if (abCanChoosePoint.Num() == NumPoints)
	{
		while (!abCanChoosePoint[result])
		{
			result = FMath::RandRange(0, NumPoints - 1);
		}
	}
	return result;
}

void APatrolmanager::ClearPatrolPoint(int32 point)
{
	abCanChoosePoint[point] = false;
}

void APatrolmanager::InitializeSquads()
{
	for (int i = 0; i < SquadNumber; i++)
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		if (ASquadManager* NewSquad = GetWorld()->SpawnActor<ASquadManager>(SpawnParams))
		{
			NewSquad->Initialize(this, WaitDuration, AvailableEnemies, PatrolRadius);
			Squads.Add(NewSquad);
		}
	}
}