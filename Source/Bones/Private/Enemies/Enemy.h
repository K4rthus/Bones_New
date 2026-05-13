#pragma once
#include "CoreMinimal.h"
#include "AIController.h"
#include "GameFramework/Character.h"
#include "ESquadStates.h"
#include "Enemy.generated.h"

class ABattleManager;
class ASquadManager;

USTRUCT()
struct FPreCombatState{
	GENERATED_BODY()
	
	FVector PreCombatLocation;
	ESquadState PreCombatState;
};

UCLASS()
class BONES_API AEnemyCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AEnemyCharacter();
	
	void Initialize(ASquadManager* squadManager);
	
	UFUNCTION(BlueprintCallable)
	bool OnPlayerSpotted();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Guard")
	bool bIsStationaryGuard = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Guard")
	FVector GuardStationPoint;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	AAIController* Controller;
	
	UPROPERTY()
	ASquadManager* SquadManager;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	ABattleManager* BattleManager;
	
	
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
	bool bIsInBattleSquad = false;
	
	ESquadState CurrentState;
	
	FPreCombatState PreCombatState;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	
	
	void OnSquadStateChanged(ESquadState newSquadState);
	
	UFUNCTION(BlueprintImplementableEvent)
	void OnSquadStateChangedBP(ESquadState newSquadState);
	
	UFUNCTION(BlueprintImplementableEvent)
	void RerunBT();
	
	UFUNCTION(BlueprintCallable) 
	void SetSquadPatrolPoint(FVector Location);
	
	UFUNCTION(BlueprintCallable) 
	void OnUnitArrived();
	
	UFUNCTION(BlueprintCallable)
	void OnSpottedInBattle();
	UFUNCTION(BlueprintCallable)
	void OnLostInBattle();
	
	void StartSearchingPlayer();
	void EndSearchingPlayer();
	
	UFUNCTION(BlueprintCallable)
	void ReturnToPreCombatState();
	
	UFUNCTION(BlueprintCallable)
	void EnemyDead();
	
	bool bHasArrivedPatrolPoint = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	FString QuestEnemyType;
};