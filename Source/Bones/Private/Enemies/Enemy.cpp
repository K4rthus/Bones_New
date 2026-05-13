#pragma once
#include "Enemy.h"
#include "SquadManager.h"
#include "AIController.h"
#include "BattleManager.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/GameSession.h"
#include "Kismet/GameplayStatics.h"
#include "Quests/QuestManager.h"

// Sets default values
AEnemyCharacter::AEnemyCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
}

// Called when the game starts or when spawned
void AEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	Controller = GetController<AAIController>();
	
	if (bIsStationaryGuard)
	{
		GuardStationPoint = GetActorLocation();
        
		TArray<AActor*> FoundActors;
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), ABattleManager::StaticClass(), FoundActors);
		if (FoundActors.Num() > 0)
		{
			BattleManager = Cast<ABattleManager>(FoundActors[0]);
		}
        
		OnSquadStateChanged(ESquadState::OnPoint);
	}
}

// Called every frame
void AEnemyCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void AEnemyCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void AEnemyCharacter::OnSquadStateChanged(ESquadState newSquadState)
{
	AAIController* AIC = GetController<AAIController>();
	if (!AIC) return;
	
	UBlackboardComponent* BB = AIC->GetBlackboardComponent();
	if (!BB) return;
	
	CurrentState = newSquadState;
	BB->SetValueAsEnum("CurrentState", newSquadState);
	
	if (bIsStationaryGuard && newSquadState == ESquadState::OnPoint)
	{
		AIC->StopMovement();
		SetActorLocation(GuardStationPoint);
	}
	
	RerunBT();
}

void AEnemyCharacter::SetSquadPatrolPoint(FVector Location)
{
	bHasArrivedPatrolPoint = false;
	AAIController* AIC = GetController<AAIController>();
	if (!AIC) 
	{
		return;
	}
	UBlackboardComponent* BB = AIC->GetBlackboardComponent();
	if (!BB) 
	{
		return;
	}
	BB->SetValueAsEnum("CurrentState", (uint8)ESquadState::InPatrol);
	BB->SetValueAsVector("SquadTargetPatrolPoint", Location);
}

void AEnemyCharacter::OnUnitArrived()
{
	if (bIsStationaryGuard) return;
	
	if (!IsValid(this)) return;
	if (!bHasArrivedPatrolPoint && IsValid(SquadManager))
	{
		bHasArrivedPatrolPoint = true;
		AAIController* AIC = GetController<AAIController>();
		if (AIC)
		{
			UBlackboardComponent* BB = AIC->GetBlackboardComponent();
			if (BB) 
			{
				BB->SetValueAsEnum("CurrentState", (uint8)ESquadState::OnPoint);
			}
		}
		SquadManager->OnUnitArrived(this);
	}
}

void AEnemyCharacter::Initialize(ASquadManager* squadManager)
{
	SquadManager = squadManager;
}

void AEnemyCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (SquadManager)
	{
		SquadManager->OnUnitDestroyed(this);
	}
	Super::EndPlay(EndPlayReason);
}

bool AEnemyCharacter::OnPlayerSpotted()
{
	bool bTemp = bIsInBattleSquad;
	if (!bIsInBattleSquad)
	{
		PreCombatState = {GetActorLocation(), CurrentState};
		bIsInBattleSquad = true;
		
		if (BattleManager)
		{
			BattleManager->AddUnit(this);
			BattleManager->FindUnits(this->GetActorLocation());
		}
		
		AAIController* AIC = GetController<AAIController>();
		if (AIC)
		{
			UBlackboardComponent* BB = AIC->GetBlackboardComponent();
			if (BB)
			{
				BB->SetValueAsVector("PreCombatPosition", GetActorLocation());
			}
		}
	}
	
	if (CurrentState == ESquadState::OnPoint && SquadManager)
	{
		SquadManager->CancelTimer();
		SquadManager->ClearArrivedUnits();
	}
	
	return !bTemp;
}

void AEnemyCharacter::OnSpottedInBattle()
{
	if (BattleManager)
	{
		BattleManager->OnEnemySpottingPlayer(this, true);
	}
}

void AEnemyCharacter::OnLostInBattle()
{
	if (BattleManager)
	{
		BattleManager->OnEnemySpottingPlayer(this, false);
	}
}

void AEnemyCharacter::StartSearchingPlayer()
{
	bIsInBattleSquad = false;
	OnSquadStateChanged(ESquadState::InLookingPlayer);
}

void AEnemyCharacter::EndSearchingPlayer()
{
	bIsInBattleSquad = false;
	
	if (bIsStationaryGuard)
	{
		OnSquadStateChanged(ESquadState::OnPoint);
        
		if (AAIController* AIC = GetController<AAIController>())
		{
			AIC->StopMovement();
			SetActorLocation(GuardStationPoint);
            
			if (UBlackboardComponent* BB = AIC->GetBlackboardComponent())
			{
				BB->SetValueAsVector("SquadTargetPatrolPoint", GuardStationPoint);
			}
		}
		return;
	}
	
	AAIController* AIC = GetController<AAIController>();
	if (AIC && AIC->GetBlackboardComponent())
	{
		UBlackboardComponent* BB = AIC->GetBlackboardComponent();
		BB->SetValueAsVector("PreCombatPosition", PreCombatState.PreCombatLocation);
	}
	OnSquadStateChanged(ESquadState::InPatrol);
}

void AEnemyCharacter::ReturnToPreCombatState()
{
	OnSquadStateChanged(PreCombatState.PreCombatState);
}

void AEnemyCharacter::EnemyDead()
{
	if (BattleManager)
	{
		BattleManager->OnUnitDestroyed(this);
	}
	
	if (SquadManager)
	{
		SquadManager->OnUnitDestroyed(this);
	}
	
	if (!QuestEnemyType.IsEmpty())
	{
		if (UQuestManager* QM = GetGameInstance()->GetSubsystem<UQuestManager>())
		{
			QM->OnEnemyKilled(QuestEnemyType);
		}
	}
	
	Destroy();
}