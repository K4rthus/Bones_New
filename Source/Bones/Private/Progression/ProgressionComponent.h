#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ProgressionSkillData.h"
#include "ProgressionParticipant.h"
#include "Quests/ExperienceInterface.h"
#include "ProgressionComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSkillUnlocked, FName, SkillID, bool, bSuccess);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSkillsUpdated, const TSet<FName>&, UnlockedSkills);

UENUM(BlueprintType)
enum class EUnlockError : uint8
{
	None,
	NotEnoughExperience,
	RequiresPreviousSkill,
	LockedByRarity,
	AlreadyUnlocked
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class BONES_API UProgressionComponent : public UActorComponent
{
	GENERATED_BODY()
	
public:
	UProgressionComponent();
	
	void ApplyModByName(FName ModName);
	
	void ApplyTriggerByName(FName TriggerName);
	
	UFUNCTION(BlueprintCallable, Category="Progression")
	bool CanUnlockSkill(FName SkillID, EUnlockError& OutError) const;
	
	UFUNCTION(BlueprintCallable, Category="Progression")
	bool TryUnlockSkill(FName SkillID);
	
	UFUNCTION(BlueprintCallable)
	void SaveUnlockedSkills(TArray<FName>& OutSkills) const;
	
	UFUNCTION(BlueprintCallable)
	void LoadUnlockedSkills(const TArray<FName>& Skills);
	
	const TSet<FName>& GetUnlockedSkills() const { return UnlockedSkills; }
	
	UFUNCTION(BlueprintCallable, Category = "Progression")
	int32 GetCurrentExperience() const;
	
	UProgressionSkillDatabase* GetSkillDatabase() const { return SkillDatabase; }
	
	UPROPERTY(BlueprintAssignable, Category="Progression")
	FOnSkillUnlocked OnSkillUnlocked;
	
	UPROPERTY(BlueprintAssignable, Category="Progression")
	FOnSkillsUpdated OnSkillsUpdated;
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Progression")
	UProgressionSkillDatabase* SkillDatabase;
	
	UPROPERTY()
	class UActorComponent* ClassServiceComponent;
	
	void CacheClassService();
	
private:
	UPROPERTY(SaveGame)
	TSet<FName> UnlockedSkills;
	
	//IProgressionParticipant* GetProgressionParticipant() const;
	
	static int32 MaxTierForRarity(ERARITY Rarity);
};