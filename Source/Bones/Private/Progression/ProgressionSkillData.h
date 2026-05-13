#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Classes.h"
#include "ProgressionSkillData.generated.h"

USTRUCT(BlueprintType)
struct FSkillInfo
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill")
	FName SkillID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill")
	ECLASS Class;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill")
	int32 BranchIndex = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill")
	int32 Tier = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill")
	int32 Cost = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill")
	FText Name;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill")
	FText Description;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill")
	FName ModRowName;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill")
	FName TriggerRowName;
};

UCLASS(BlueprintType)
class BONES_API UProgressionSkillDatabase : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skills")
	TArray<FSkillInfo> Skills;

	const FSkillInfo* GetSkillByID(FName ID) const
	{
		return Skills.FindByPredicate([ID](const FSkillInfo& S) { return S.SkillID == ID; });
	}

	TArray<FSkillInfo> GetSkillsForClassAndBranch(ECLASS Class, int32 Branch) const
	{
		TArray<FSkillInfo> Result;
		for (const FSkillInfo& S : Skills)
		{
			if (S.Class == Class && S.BranchIndex == Branch)
			{
				Result.Add(S);
			}
		}
		Result.Sort([](const FSkillInfo& A, const FSkillInfo& B)
		{
			if (A.Tier != B.Tier) return A.Tier < B.Tier;
			return A.SkillID.FastLess(B.SkillID);
		});
		return Result;
	}
};