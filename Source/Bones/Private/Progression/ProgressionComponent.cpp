#include "ProgressionComponent.h"
#include "GameFramework/Actor.h"
#include "UObject/NameTypes.h"
#include "Quests/ExperienceInterface.h"

UProgressionComponent::UProgressionComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SkillDatabase = nullptr;
	ClassServiceComponent = nullptr;
}

void UProgressionComponent::CacheClassService()
{
	if (ClassServiceComponent) return;
	AActor* Owner = GetOwner();
	if (!Owner) return;
	
	TArray<UActorComponent*> Comps;
	Owner->GetComponents(Comps);
	for (UActorComponent* Comp : Comps)
	{
		if (Comp && Comp->GetName().Contains(TEXT("ClassService")))
		{
			ClassServiceComponent = Comp;
			break;
		}
	}
}

void UProgressionComponent::ApplyModByName(FName ModName)
{
	CacheClassService();
	if (!ClassServiceComponent)
	{
		UE_LOG(LogTemp, Warning, TEXT("ProgressionComponent: ClassService nof found"));
		return;
	}
	
	UFunction* Func = ClassServiceComponent->FindFunction(FName("ApplyModByName"));
	if (!Func)
	{
		UE_LOG(LogTemp, Warning, TEXT("ProgressionComponent: ApplyModByName function nof found"));
		return;
	}
	
	struct FApplyModByNameParams
	{
		FName ModName;
	} Params;
	Params.ModName = ModName;
	
	ClassServiceComponent->ProcessEvent(Func, &Params);
}

void UProgressionComponent::ApplyTriggerByName(FName TriggerName)
{
	CacheClassService();
	if (!ClassServiceComponent)
	{
		UE_LOG(LogTemp, Warning, TEXT("ProgressionComponent: ClassService not found for trigger"));
		return;
	}

	UFunction* Func = ClassServiceComponent->FindFunction(FName("ApplyTriggerByName"));
	if (!Func)
	{
		UE_LOG(LogTemp, Warning, TEXT("ProgressionComponent: ApplyTriggerByName function not found"));
		return;
	}

	struct FApplyTriggerByNameParams
	{
		FName TriggerName;
	} Params;
	Params.TriggerName = TriggerName;

	ClassServiceComponent->ProcessEvent(Func, &Params);
}

/*
IProgressionParticipant* UProgressionComponent::GetProgressionParticipant() const
{
	return Cast<IProgressionParticipant>(GetOwner());
}
*/

int32 UProgressionComponent::MaxTierForRarity(ERARITY Rarity)
{
	switch (Rarity)
	{
	case ERARITY::Common: return 1;
	case ERARITY::Rare: return 2;
	case ERARITY::Epic: return 3;
	case ERARITY::Legend: return 4;
	default: return 1;
	}
}

bool UProgressionComponent::CanUnlockSkill(FName SkillID, EUnlockError& OutError) const
{
	OutError = EUnlockError::None;
	
	if (!SkillDatabase) return false;
	
	const FSkillInfo* Skill = SkillDatabase->GetSkillByID(SkillID);
	if (!Skill) return false;
	
	if (UnlockedSkills.Contains(SkillID))
	{
		OutError = EUnlockError::AlreadyUnlocked;
		return false;
	}
	
	if (!GetOwner() || !GetOwner()->GetClass()->ImplementsInterface(UProgressionParticipant::StaticClass()))
	{
		UE_LOG(LogTemp, Warning, TEXT("ProgressionComponent: Owner doesn't implement IProgressionParticipant"));
		return false;
	}

	int32 CurrentExp = IProgressionParticipant::Execute_GetCurrentExperience(GetOwner());
	if (CurrentExp < Skill->Cost)
	{
		OutError = EUnlockError::NotEnoughExperience;
		return false;
	}

	ERARITY CurrentRarity = IProgressionParticipant::Execute_GetCurrentRarity(GetOwner());
	if (Skill->Tier > MaxTierForRarity(CurrentRarity))
	{
		OutError = EUnlockError::LockedByRarity;
		return false;
	}
	
	if (Skill->Tier == 0)
	{
		return true;
	} 
	else if (Skill->Tier < 4)
	{
		bool bHasPrevious = false;
		TArray<FSkillInfo> BranchSkills = SkillDatabase->GetSkillsForClassAndBranch(Skill->Class, Skill->BranchIndex);
		for (const FSkillInfo& PrevSkill : BranchSkills)
		{
			if (PrevSkill.Tier == Skill->Tier - 1 && UnlockedSkills.Contains(PrevSkill.SkillID))
			{
				bHasPrevious = true;
				break;
			}
		}
		if (!bHasPrevious)
		{
			OutError = EUnlockError::RequiresPreviousSkill;
			return false;
		}
	} else
	{
		int32 UnlockedCount = 0;
		int32 RequiredCount = 0;
		TArray<FSkillInfo> BranchSkills = SkillDatabase->GetSkillsForClassAndBranch(Skill->Class, Skill->BranchIndex);
		for (const FSkillInfo& Tier3Skill : BranchSkills)
		{
			if (Tier3Skill.Tier == 3)
			{
				RequiredCount++;
				if (UnlockedSkills.Contains(Tier3Skill.SkillID))
				{
					UnlockedCount++;
				}
			}
		}
		if (UnlockedCount < RequiredCount)
		{
			OutError = EUnlockError::RequiresPreviousSkill;
			return false;
		}
	}

	return true;
}

bool UProgressionComponent::TryUnlockSkill(FName SkillID)
{
	EUnlockError Error;
	if (!CanUnlockSkill(SkillID, Error))
	{
		return false;
	}
	
	const FSkillInfo* Skill = SkillDatabase->GetSkillByID(SkillID);
	if (!Skill) return false;
	
	AActor* Owner = GetOwner();
	if (!Owner || !Owner->GetClass()->ImplementsInterface(UExperienceInterface::StaticClass()))
	{
		UE_LOG(LogTemp, Warning, TEXT("ProgressionComponent: Owner doesn't implement IExperienceInterface"));
		return false;
	}

	int32 Cost = Skill->Cost;
	IExperienceInterface::Execute_AddExperience(Owner, -Cost);
	
	UnlockedSkills.Add(SkillID);
	
	if (!Skill->TriggerRowName.IsNone())
	{
		ApplyTriggerByName(Skill->TriggerRowName);
	}
	else if (!Skill->ModRowName.IsNone())
	{
		ApplyModByName(Skill->ModRowName);
	}

	OnSkillUnlocked.Broadcast(SkillID, true);
	OnSkillsUpdated.Broadcast(UnlockedSkills);

	OnSkillUnlocked.Broadcast(SkillID, true);
	OnSkillsUpdated.Broadcast(UnlockedSkills);
	return true;
}

void UProgressionComponent::SaveUnlockedSkills(TArray<FName>& OutSkills) const
{
	OutSkills = UnlockedSkills.Array();
}

void UProgressionComponent::LoadUnlockedSkills(const TArray<FName>& Skills)
{
	TSet<FName> OldSkills = UnlockedSkills;
	UnlockedSkills = TSet<FName>(Skills);
	
	for (const FName& SkillID : Skills)
	{
		if (!OldSkills.Contains(SkillID))
		{
			if (const FSkillInfo* Skill = SkillDatabase->GetSkillByID(SkillID))
			{
				if (!Skill->TriggerRowName.IsNone())
				{
					ApplyTriggerByName(Skill->TriggerRowName);
				}
				else if (!Skill->ModRowName.IsNone())
				{
					ApplyModByName(Skill->ModRowName);
				}
			}
		}
	}
	
	OnSkillsUpdated.Broadcast(UnlockedSkills);
}

int32 UProgressionComponent::GetCurrentExperience() const
{
	AActor* Owner = GetOwner();
	if (Owner && Owner->GetClass()->ImplementsInterface(UProgressionParticipant::StaticClass()))
	{
		return IProgressionParticipant::Execute_GetCurrentExperience(Owner);
	}
	return 0;
}