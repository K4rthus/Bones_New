#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "ProgressionSkillData.h"
#include "SkillNodeWidget.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSkillNodeHovered, const FSkillInfo&, SkillInfo);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSkillNodeClicked, FName, SkillID);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSkillNodeUnhovered);

UCLASS()
class BONES_API USkillNodeWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Skill Node")
	void SetupNode(const FSkillInfo& InSkillInfo, bool bInUnlocked, bool bInAvailable);

	void FlashError();

	FOnSkillNodeHovered OnHovered;
	FOnSkillNodeClicked OnClicked;
	FOnSkillNodeUnhovered OnUnhovered;
	
	UFUNCTION(BlueprintCallable)
	void SetColor(FLinearColor InColor, float InOpacity = 1.0f);

	void SetInteractive(bool bInteractive);

protected:
	UPROPERTY(meta = (BindWidget))
	UButton* SkillButton;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* SkillNameText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* CostText;

	virtual void NativeConstruct() override;

private:
	FSkillInfo SkillInfo;
	bool bIsUnlocked = false;
	bool bAvailableState = false;

	FLinearColor NormalColor;
	float NormalOpacity = 1.0f;
	FTimerHandle FlashTimerHandle;

	UFUNCTION()
	void OnButtonHovered();
	UFUNCTION()
	void OnButtonUnhovered();
	UFUNCTION()
	void OnButtonPressed();
};