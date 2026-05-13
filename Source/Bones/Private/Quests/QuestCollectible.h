#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "QuestCollectible.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class UQuestManager;

UCLASS()
class BONES_API AQuestCollectible : public AActor
{
	GENERATED_BODY()

public:
	AQuestCollectible();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	FString QuestItemID;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UBoxComponent* TriggerZone;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UStaticMeshComponent* Mesh;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
						UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
						bool bFromSweep, const FHitResult& SweepResult);
	
	UFUNCTION()
	void OnQuestStarted(const FString& QuestID);

	UFUNCTION()
	void OnQuestCompleted(const FString& QuestID);

	void UpdateActiveState();
	
	UPROPERTY()
	bool bIsActive = false;
	
	UFUNCTION(BlueprintImplementableEvent, Category = "Quest")
	void OnCollected();
};