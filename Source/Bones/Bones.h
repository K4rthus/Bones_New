#pragma once

#include "CoreMinimal.h"
#include "SaveGame/SaveGameData.h"
#include "Bones.generated.h"

UCLASS()
class BONES_API UBonesGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Category = "Save System")
	FGameSaveData PendingLoadData;

	UPROPERTY(BlueprintReadWrite, Category = "Save System")
	bool bIsLoadingGame = false;

	UPROPERTY(BlueprintReadWrite, Category = "Save System")
	int32 LoadingSlotIndex = -1;

	UFUNCTION(BlueprintCallable, Category = "Save System")
	void PrepareLoadGame(int32 SlotIndex, const FGameSaveData& SaveData);

	UFUNCTION(BlueprintCallable, Category = "Save System")
	void ClearPendingLoad();
};