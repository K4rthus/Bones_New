#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "QuestStructs.h"
#include "QuestManager.generated.h"

class UQuestGlobalSubsystem;
class UQuestLevelSubsystem;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnQuestStarted, const FString&, QuestID);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnQuestUpdated, const FString&, QuestID);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnQuestCompleted, const FString&, QuestID);

UCLASS()
class BONES_API UQuestManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	
	UFUNCTION(BlueprintCallable, Category = "Quests")
	bool StartQuest(const FString& QuestID);
	
	void OnEnemyKilled(const FString& EnemyType);
	void OnItemCollected(const FString& ItemID);
	
	UFUNCTION(BlueprintCallable)
	void OnTalkToNPC(const FString& NPC_ID);
	
	UFUNCTION(BlueprintCallable, Category = "Quests")
	TArray<FQuestProgress> GetActiveQuests() const;
	
	const FQuestData* GetQuestData(const FString& QuestID) const;
	
	UPROPERTY(BlueprintAssignable, Category = "Quests")
	FOnQuestStarted OnQuestStarted;
	
	UPROPERTY(BlueprintAssignable, Category = "Quests")
	FOnQuestUpdated OnQuestUpdated;
	
	UPROPERTY(BlueprintAssignable, Category = "Quests")
	FOnQuestCompleted OnQuestCompleted;
	
	UFUNCTION(BlueprintCallable, Category = "Quests")
	bool TryTurnInQuest(const FString& QuestID, const FString& DialogueID);
	
private:
	void LoadAllQuestsFromDisk();
	bool CompleteQuest(const FString& QuestID);
	
	FQuestProgress* FindActiveQuest(const FString& QuestID);
	
	UPROPERTY()
	TMap<FString, FQuestData> LoadedQuests;
	
	UPROPERTY()
	UQuestGlobalSubsystem* GlobalSubsystem;
	
	void ProcessMapForType(EQuestObjectiveType Type, const FString& TargetID);
	
	void ProcessKillProgress(const FString& TargetID);
	void ProcessCollectProgress(const FString& TargetID);
};
