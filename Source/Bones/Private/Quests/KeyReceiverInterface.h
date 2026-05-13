#pragma once

#include "CoreMinimal.h"
#include "InteractableKeys.h"
#include "KeyReceiverInterface.generated.h"

UINTERFACE(Blueprintable)
class UKeyReceiverInterface : public UInterface
{
	GENERATED_BODY()
};

class IKeyReceiverInterface
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Keys")
	void AddKeys(const TArray<EInteractableKeys>& NewKeys);
};
