// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MainSaveGame.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SaveManager.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSaveCompleted, bool, bSuccess);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLoadCompleted, bool, bSuccess);

UCLASS()
class BONES_API USaveManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	
	static constexpr int32 MAX_SAVE_SLOTS = 1;
	
	UPROPERTY(BlueprintReadWrite, Category = "Save System")
	int32 ActiveSlotIndex = 0;
	

	UPROPERTY(BlueprintAssignable, Category = "Save System")
	FOnSaveCompleted OnSaveCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Save System")
	FOnLoadCompleted OnLoadCompleted;
	

	UFUNCTION(BlueprintCallable, Category = "Save System")
	void SetCurrentSlot(int32 SlotIndex);

	UFUNCTION(BlueprintPure, Category = "Save System")
	int32 GetCurrentSlot() const;

	UFUNCTION(BlueprintPure, Category = "Save System")
	FString GetCurrentSlotName() const;

	UFUNCTION(BlueprintPure, Category = "Save System")
	static FString GetSlotName(int32 SlotIndex);
	
	UFUNCTION(BlueprintPure, Category = "Save System")
	bool HasSaveInSlot(int32 SlotIndex) const;

	UFUNCTION(BlueprintPure, Category = "Save System")
	bool HasAnySave() const;
	
	
	
	UFUNCTION(BlueprintCallable, Category = "Save System")
	bool SaveGame(const FGameSaveData& SaveData);

	UFUNCTION(BlueprintCallable, Category = "Save System")
	bool LoadGame(FGameSaveData& OutSaveData);

	UFUNCTION(BlueprintCallable, Category = "Save System")
	bool DeleteSaveInSlot(int32 SlotIndex);

private:
	UPROPERTY()
	TArray<UMainSaveGame*> SaveSlots;
	
	UPROPERTY()
	UMainSaveGame* ActiveSaveSlot;
};
