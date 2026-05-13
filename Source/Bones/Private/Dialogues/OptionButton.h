#pragma once

#include "CoreMinimal.h"
#include "Components/Button.h"
#include "OptionButton.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnOptionClicked, int32, OptionIndex);

UCLASS()
class BONES_API UOptionButton : public UButton
{
	GENERATED_BODY()

public:
	int32 OptionIndex = -1;

	UPROPERTY(BlueprintAssignable, Category = "Dialogue")
	FOnOptionClicked OnOptionClicked;

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override
	{
		TSharedRef<SWidget> Widget = Super::RebuildWidget();
		OnClicked.AddDynamic(this, &UOptionButton::HandleClick);
		return Widget;
	}

	UFUNCTION()
	void HandleClick()
	{
		OnOptionClicked.Broadcast(OptionIndex);
	}
};