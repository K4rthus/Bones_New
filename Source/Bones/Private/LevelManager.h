// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SaveGame/SaveGameData.h"
#include "LevelManager.generated.h"

UCLASS()
class BONES_API ALevelManager : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ALevelManager();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	int CachedLevel = 0;
	FPlayerData CachedPlayer;
	
	class USaveManager* SaveManager = nullptr;
	
	void InitializeSaveManager();
	
public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UFUNCTION(BlueprintCallable)
	void SavePlayerData(const FPlayerData& playerData, const int32& LevelScore, const int32& TavernScore);
	
	UFUNCTION(BlueprintCallable)
	void LoadGame();
	
	UFUNCTION(BlueprintCallable)
	bool LoadGameData(FGameSaveData& OutSaveData);
	
	UFUNCTION(BlueprintCallable)
	int32 IncreaseLevel();
	
	UFUNCTION(BlueprintCallable)
	bool HasSaveGame() const;
	
	UFUNCTION(BlueprintCallable)
	int32 GetCurrentLevel() {return CachedLevel;};
	
	UFUNCTION(BlueprintCallable)
	FPlayerData GetPlayerData() {return CachedPlayer;};
};
