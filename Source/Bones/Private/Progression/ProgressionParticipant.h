#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Classes.h"
#include "ProgressionParticipant.generated.h"

UINTERFACE(MinimalAPI, Blueprintable)
class UProgressionParticipant : public UInterface
{
	GENERATED_BODY()
};

class IProgressionParticipant
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Progression")
	int32 GetCurrentExperience() const;
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Progression")
	ECLASS GetCurrentClass() const;
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Progression")
	ERARITY GetCurrentRarity() const;
};
