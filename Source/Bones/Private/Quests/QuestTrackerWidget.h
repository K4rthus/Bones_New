#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "QuestStructs.h"
#include "QuestTrackerWidget.generated.h"

class UQuestManager;
class UVerticalBox;
class UTextBlock;

UCLASS()
class BONES_API UQuestTrackerWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintCallable)
	void Init(UQuestManager* InQuestManager);

protected:
	UPROPERTY(meta = (BindWidget))
	UVerticalBox* QuestsContainer;

	void RefreshAll();

	UPROPERTY()
	UQuestManager* QuestManager;

private:
	FTimerHandle RefreshTimerHandle;
};