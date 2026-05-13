// Fill out your copyright notice in the Description page of Project Settings.


#include "SaveManager.h"
#include "Dialogues/DialogueGlobalSubsystem.h"
#include "Kismet/GameplayStatics.h"

void USaveManager::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	ActiveSlotIndex = 0;
}

void USaveManager::SetCurrentSlot(int32 SlotIndex)
{
	if (SlotIndex >= 0 && SlotIndex < MAX_SAVE_SLOTS)
	{
		ActiveSlotIndex = SlotIndex;
	}
}

int32 USaveManager::GetCurrentSlot() const
{
	return ActiveSlotIndex;
}

FString USaveManager::GetCurrentSlotName() const
{
	return GetSlotName(ActiveSlotIndex);
}

FString USaveManager::GetSlotName(int32 SlotIndex)
{
	return FString::Printf(TEXT("SaveSlot_%d"), SlotIndex);
}



bool USaveManager::HasSaveInSlot(int32 SlotIndex) const
{
	return UGameplayStatics::DoesSaveGameExist(GetSlotName(SlotIndex), 0);
}

bool USaveManager::HasAnySave() const
{
	for (int32 i = 0; i < MAX_SAVE_SLOTS; i++)
	{
		if (HasSaveInSlot(i))
		{
			return true;
		}
	}
	return false;
}

bool USaveManager::SaveGame(const FGameSaveData& NewSaveData)
{
	UMainSaveGame* SaveGame = Cast<UMainSaveGame>(
		UGameplayStatics::CreateSaveGameObject(UMainSaveGame::StaticClass()));
	
	if (!SaveGame)
	{
		return false;
	}
	
	SaveGame->GameSaveData = NewSaveData;
	SaveGame->ActiveSaveSlot = ActiveSlotIndex;
	
	
	if (auto* GlobalSys = GetGameInstance()->GetSubsystem<UDialogueGlobalSubsystem>())
	{
		GlobalSys->SaveGlobalState();
	}
	
	bool bSuccess = UGameplayStatics::SaveGameToSlot(SaveGame, GetCurrentSlotName(), 0);
	
	OnSaveCompleted.Broadcast(bSuccess);
	return bSuccess;
}

bool USaveManager::LoadGame(FGameSaveData& OutSaveData)
{
	if (!HasSaveInSlot(ActiveSlotIndex))
	{
		OnLoadCompleted.Broadcast(false);
		return false;
	}
	
	UMainSaveGame* LoadedGame = Cast<UMainSaveGame>(
	UGameplayStatics::LoadGameFromSlot(GetCurrentSlotName(), 0));
    
	if (LoadedGame)
	{
		OutSaveData = LoadedGame->GameSaveData;
		ActiveSlotIndex = LoadedGame->ActiveSaveSlot;
		
		if (auto* GlobalSys = GetGameInstance()->GetSubsystem<UDialogueGlobalSubsystem>())
		{
			GlobalSys->LoadGlobalState();
		}
		
		OnLoadCompleted.Broadcast(true);
		return true;
	}
	
	OnLoadCompleted.Broadcast(false);
	return false;
}

bool USaveManager::DeleteSaveInSlot(int32 SlotIndex)
{
	if (HasSaveInSlot(SlotIndex))
	{
		return UGameplayStatics::DeleteGameInSlot(GetSlotName(SlotIndex), 0);
	}
	return false;
}
