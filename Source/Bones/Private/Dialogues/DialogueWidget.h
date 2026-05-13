#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DialogueStructs.h"
#include "DialogueWidget.generated.h"

class UDialogueSession;
class UTextBlock;
class UVerticalBox;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDialogueClosed);

UCLASS()
class BONES_API UDialogueWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Dialogue")
	void SetDialogueSession(UDialogueSession* NewSession);
	
	UFUNCTION(BlueprintImplementableEvent)
	void CloseWidget();
	
	UPROPERTY(BlueprintAssignable, Category = "Dialogue")
	FOnDialogueClosed OnDialogueClosed;

protected:
	virtual void NativeConstruct() override;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* NPCTextBlock;

	UPROPERTY(meta = (BindWidget))
	UVerticalBox* OptionsContainer;

private:
	void RefreshUI();

	UFUNCTION()
	void OnOptionSelected(int32 OptionIndex);

	UPROPERTY()
	UDialogueSession* DialogueSession;

	void CloseDialogue();
};