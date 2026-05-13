#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "ExperienceInterface.generated.h"

UINTERFACE(MinimalAPI, Blueprintable)
class UExperienceInterface : public UInterface
{
	GENERATED_BODY()
};

class IExperienceInterface
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Experience")
	void AddExperience(int32 Amount);
};