#pragma once

#include "SkillTreeWidget.h"
#include "Classes.h"
#include "PreviewSkillTreeWidget.generated.h"

UCLASS()
class BONES_API UPreviewSkillTreeWidget : public USkillTreeWidget
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable)
	void SetupPreview(ECLASS InClass, ERARITY InRarity);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UProgressionSkillDatabase* PreviewSkillDatabase;
	
protected:
	void PopulateBranchPreview(int32 BranchIndex, UVerticalBox* BranchBox);

private:
	ECLASS CurrentClass;
	ERARITY CurrentRarity;
};