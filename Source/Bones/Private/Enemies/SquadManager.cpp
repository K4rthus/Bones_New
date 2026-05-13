#include "SquadManager.h"
#include "ProceduralGeneration/Patrolmanager.h"
#include "Enemy.h"
#include "NavigationSystem.h"

ASquadManager::ASquadManager()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ASquadManager::Initialize(APatrolmanager* patrolManager, float waitDuration, TArray<TSubclassOf<AEnemyCharacter>> availableEnemies, float patrolRadius)
{
	PatrolManager = patrolManager;
	WaitDuration = waitDuration;
	AvailableEnemies = availableEnemies;
	PatrolRadius = patrolRadius;
	
	ChooseNextPatrolPoint();
	
	SpawnUnits();
	
	StartPatrol();
}

void ASquadManager::SpawnUnits()
{
    Units.Empty();    
	UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
	FVector Center = PatrolManager->GetPatrolPoint(CurrentPatrolPointIndex);
	
	for (int i = 0; i < CurrentUnitNumber; i++)
	{
		float Angle = FMath::RandRange(0.f, 2.f * PI);
		float Dist = FMath::RandRange(0.f, 1.f);
		FVector Offset = FVector(FMath::Cos(Angle), FMath::Sin(Angle), 0) * Dist;
		FVector SpawnLocation = Center + Offset;
		
		if (NavSys)
		{
			FNavLocation navLocation;
			if (NavSys->ProjectPointToNavigation(SpawnLocation, navLocation, FVector(1000, 1000, 1000)))
			{
				SpawnLocation = navLocation;
			}
			else
			{
				for (int32 Attempt = 0; Attempt < 5; Attempt++)
				{
					Offset = FVector(FMath::Cos(Angle + Attempt), FMath::Sin(Angle + Attempt), 0.f) * (Dist + 100.f * Attempt);
					FVector NewLoc = Center + Offset;
					if (NavSys->ProjectPointToNavigation(NewLoc, navLocation, FVector(1000.f, 1000.f, 1000.f)))
					{
						SpawnLocation = navLocation.Location;
						break;
					}
				}
			}
			
			FActorSpawnParameters SpawnParams;
			SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
			AEnemyCharacter* unit = GetWorld()->SpawnActor<AEnemyCharacter>(AvailableEnemies[0], SpawnLocation, FRotator::ZeroRotator, SpawnParams);
			
			if (unit)
			{
				Units.Add(unit);
				unit->Initialize(this);
				UE_LOG(LogTemp, Log, TEXT("Противник создан на координатах %s"), *SpawnLocation.ToString());
			}
			else
			{
				UE_LOG(LogTemp, Log, TEXT("Ошибка при спавне на координатах %s"), *SpawnLocation.ToString());
			}
		}
	}
	
	CurrentUnitNumber = Units.Num();
}

void ASquadManager::StartPatrol()
{
	if (GetWorld() && PatrolTImer.IsValid())
		GetWorld()->GetTimerManager().ClearTimer(PatrolTImer);
    
	ChooseNextPatrolPoint();
	CurrentSquadState = ESquadState::InPatrol;
	ChangeSquadState(CurrentSquadState);
	MoveAllUnitsToCurrentPatrolPoint();
}

void ASquadManager::ChooseNextPatrolPoint()
{
	int32 oldIndex = CurrentPatrolPointIndex;
	CurrentPatrolPointIndex = PatrolManager->GetRandomPoint();
}

void ASquadManager::MoveAllUnitsToCurrentPatrolPoint()
{
	if (Units.Num() == 0) 
	{
		return;
	}

	FVector Center = PatrolManager->GetPatrolPoint(CurrentPatrolPointIndex);
	int32 NumUnits = Units.Num();

	float AngleStep = (2.0f * PI) / NumUnits;

	for (int32 i = 0; i < NumUnits; ++i)
	{
		float Angle = i * AngleStep;
		FVector Offset = FVector(FMath::Cos(Angle), FMath::Sin(Angle), 0.0f) * PatrolRadius;
		FVector TargetPoint = Center + Offset;
		
		if (UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld()))
		{
			FNavLocation NavLoc;
			NavSys->ProjectPointToNavigation(TargetPoint, NavLoc, FVector(500.0f, 500.0f, 500.0f));
			TargetPoint = NavLoc.Location;
		}

		Units[i]->SetSquadPatrolPoint(TargetPoint);
	}
	UE_LOG(LogTemp, Warning, TEXT("Инициализировано движение"));
}

void ASquadManager::OnUnitDied(class AEnemyCharacter* Unit)
{
	Units.Remove(Unit);
	CurrentUnitNumber--;
	
	CurrentSquadState = ESquadState::InBattle;
	ChangeSquadState(CurrentSquadState);
}

void ASquadManager::OnUnitArrived(class AEnemyCharacter* Unit)
{
	CurrentArrivedUnitNumber++;
	UE_LOG(LogTemp, Warning, TEXT("Юнит номер %d прибыл на место, всего должно быть %d"), CurrentArrivedUnitNumber, CurrentUnitNumber);
	
	if (CurrentArrivedUnitNumber >= CurrentUnitNumber)
	{	
		CurrentArrivedUnitNumber = 0;
		CurrentSquadState = ESquadState::OnPoint;
		ChangeSquadState(CurrentSquadState);
		OnAllUnitsOnPoint();
	}
}

void ASquadManager::OnEnemySpotted(class APlayerCharacter* Player)
{
	CurrentSquadState = ESquadState::InBattle;
	ChangeSquadState(CurrentSquadState);
}

void ASquadManager::OnWaitTimerFinished()
{
	UE_LOG(LogTemp, Warning, TEXT("Время ожидания окончено, начинается движение к новой точке"));
	StartPatrol();
}

void ASquadManager::OnAllUnitsOnPoint()
{
	if (!GetWorld())
	{
		return;
	}
	GetWorld()->GetTimerManager().SetTimer(PatrolTImer, this, &ASquadManager::OnWaitTimerFinished, WaitDuration, false);
}

void ASquadManager::ChangeSquadState(ESquadState NewSquadState)
{
	for (int32 i = Units.Num() - 1; i >= 0; i--)
	{
		AEnemyCharacter* enemy = Units[i];
		if (enemy)
		{
			enemy->OnSquadStateChanged(NewSquadState);
		}
		else
		{
			Units.RemoveAt(i);
		}
	}
	CurrentUnitNumber = Units.Num();
}

void ASquadManager::OnUnitDestroyed(AEnemyCharacter* Unit)
{
	int32 before = Units.Num();
	Units.Remove(Unit);
	UE_LOG(LogTemp, Error, TEXT("Юнит уничтожен, было %d, стало %d"), before, Units.Num());
	CurrentUnitNumber = Units.Num();
}

void ASquadManager::CancelTimer()
{
	if (PatrolTImer.IsValid())
	{
		GetWorld()->GetTimerManager().ClearTimer(PatrolTImer);
		PatrolTImer.Invalidate();
	}
}

void ASquadManager::ClearArrivedUnits()
{
	CurrentArrivedUnitNumber = 0;
	for (AEnemyCharacter* Unit : Units)
	{
		if (Unit && Unit->bHasArrivedPatrolPoint)
		{
			Unit->bHasArrivedPatrolPoint = false;
		}
	}
}