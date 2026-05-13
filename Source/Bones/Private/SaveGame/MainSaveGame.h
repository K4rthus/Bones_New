// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SaveGameData.h"
#include "GameFramework/SaveGame.h"
#include "MainSaveGame.generated.h"

/**
 * 
 */
UCLASS()
class BONES_API UMainSaveGame : public USaveGame
{
	GENERATED_BODY()
	
public:
	
	UPROPERTY(BlueprintReadWrite)
	FGameSaveData GameSaveData;
	
	UPROPERTY(BlueprintReadWrite)
	int32 ActiveSaveSlot = -1;
	
	UFUNCTION(BlueprintCallable)
	void ChangeName(const FString& NewName);
	
	UFUNCTION(BlueprintCallable)
	void LoadGame(const int32& RequiredSaveSlot);
};
