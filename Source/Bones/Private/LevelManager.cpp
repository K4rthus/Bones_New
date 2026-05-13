// Fill out your copyright notice in the Description page of Project Settings.


#include "LevelManager.h"

#include "SaveGame/SaveManager.h"


// Sets default values
ALevelManager::ALevelManager()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void ALevelManager::BeginPlay()
{
	Super::BeginPlay();
	InitializeSaveManager();
	
}

// Called every frame
void ALevelManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ALevelManager::InitializeSaveManager()
{
	UGameInstance* GameInstance = GetGameInstance();
	if (GameInstance)
	{
		SaveManager = GameInstance->GetSubsystem<USaveManager>();
	}
}

void ALevelManager::SavePlayerData(const FPlayerData& playerData, const int32& LevelScore, const int32& TavernScore)
{
	if (!SaveManager)
	{
		return;
	}
	
	CachedPlayer = playerData;
	
	FGameSaveData SaveData;
	SaveData.CurrentLevel = CachedLevel;
	SaveData.PlayerData = CachedPlayer;
	SaveData.SlotTime = FDateTime::Now();
	SaveData.ScoreAmountGameLevel = LevelScore;
	SaveData.ScoreAmountTavern = TavernScore;
	
	SaveManager->SaveGame(SaveData);
}

void ALevelManager::LoadGame()
{
	if (!SaveManager)
	{
		return;
	}
	
	FGameSaveData LoadData;
	if (SaveManager->LoadGame(LoadData))
	{
		CachedLevel = LoadData.CurrentLevel;
		CachedPlayer = LoadData.PlayerData;
	} 
	else
	{
		CachedLevel = 0;
		CachedPlayer = FPlayerData();
	}
}

int32 ALevelManager::IncreaseLevel()
{
	CachedLevel++;
	
	if (SaveManager)
	{
		FGameSaveData SaveData;
		SaveData.CurrentLevel = CachedLevel;
		SaveData.PlayerData = CachedPlayer;
		SaveData.SlotTime = FDateTime::Now();
		
		SaveManager->SaveGame(SaveData);
	}
	
	return CachedLevel;
}

bool ALevelManager::HasSaveGame() const
{
	if (!SaveManager)
	{
		return false;
	}
	return SaveManager->HasAnySave();
}

bool ALevelManager::LoadGameData(FGameSaveData& OutSaveData)
{
	if (!SaveManager)
	{
		return false;
	}
	
	bool bSuccess = SaveManager->LoadGame(OutSaveData);
	if (bSuccess)
	{
		CachedLevel = OutSaveData.CurrentLevel;
		CachedPlayer = OutSaveData.PlayerData;
	}
	
	return bSuccess;
}