#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DialogueNPC.generated.h"

class UDialogueWidget;

UCLASS()
class BONES_API ADialogueNPC : public AActor
{
	GENERATED_BODY()

public:
	ADialogueNPC();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dialogue")
	FString DialogueID = "village_elder";

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dialogue|UI")
	TSubclassOf<UDialogueWidget> DialogueWidgetClass;

	UFUNCTION(BlueprintCallable, Category = "Dialogue")
	void StartDialogue(APlayerController* PlayerController);
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dialogue|Quest")
	FString QuestNPC_ID;
protected:
	virtual void BeginPlay() override;
};