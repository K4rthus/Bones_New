#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/VerticalBox.h"
#include "Components/TextBlock.h"
#include "ProgressionComponent.h"
#include "SkillNodeWidget.h"
#include "SkillTreeWidget.generated.h"

UCLASS()
class BONES_API USkillTreeWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Skill Tree")
	void Setup(ECLASS PlayerClass);
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill Tree")
	TSubclassOf<USkillNodeWidget> SkillNodeWidgetClass;
	
	UFUNCTION(BlueprintCallable)
	void SetProgressionComponent(UProgressionComponent* InComponent);
	
	UFUNCTION()
	void OnNodeHovered(const FSkillInfo& SkillInfo);
	UFUNCTION()
	void OnNodeClicked(FName SkillID);
	UFUNCTION()
	void OnNodeUnhovered();

protected:
	virtual void NativeConstruct() override;
	
	UPROPERTY(meta = (BindWidget))
	UVerticalBox* BranchBox_0;

	UPROPERTY(meta = (BindWidget))
	UVerticalBox* BranchBox_1;

	UPROPERTY(meta = (BindWidget))
	UVerticalBox* BranchBox_2;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* SkillTooltipText;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* MessageText;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* ExperienceText;

private:
	ECLASS CurrentClass;
	UPROPERTY()
	UProgressionComponent* ProgressionComponent;
	
	void PopulateBranch(int32 BranchIndex, UVerticalBox* BranchBox);
	
	void ShowMessage(const FString& Msg, bool bSuccess);
	FTimerHandle MessageTimerHandle;
	
	void UpdateExperienceDisplay();
	
	UPROPERTY()
	TMap<FName, USkillNodeWidget*> SkillNodeMap;
};