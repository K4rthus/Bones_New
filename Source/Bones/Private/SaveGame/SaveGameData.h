// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include <map>

#include "CoreMinimal.h"
#include "UObject/ObjectMacros.h"
#include <unordered_map>

#include "Classes.h"
#include "InteractableKeys.h"
#include "SaveGameData.generated.h"

UENUM(BlueprintType)
enum class E_TavernSelectionState : uint8
{
	None UMETA(DisplayName = "Ничего не выбрано"),
	ClassSelected UMETA(DisplayName = "Класс выбран"),
	SkillSelected UMETA(DisplayName = "Класс и умение выбраны"),
	WeaponSelected UMETA(DisplayName = "Выбор окончен")
};

USTRUCT(BlueprintType)
struct FClassActorSaveData
{
	GENERATED_BODY();
	
	UPROPERTY(BlueprintReadWrite)
	FName ActorID;
	
	UPROPERTY(BlueprintReadWrite)
	FString Pose;
	
	UPROPERTY(BlueprintReadWrite)
	bool hasClass = false;
	
	UPROPERTY(BlueprintReadWrite)
	FString ClassName;
	
	UPROPERTY(BlueprintReadWrite)
	FString RarityName;
	
	UPROPERTY(BlueprintReadWrite)
	bool isClikable = true;
	
	UPROPERTY(BlueprintReadWrite)
	bool isDestroyed = false;
};

USTRUCT(BlueprintType)
struct FTavernGameData
{
	GENERATED_BODY();
	
	UPROPERTY(BlueprintReadWrite)
	TArray<FClassActorSaveData> ClassActors;
	
	UPROPERTY(BlueprintReadWrite)
	TArray<FString> SkillNames;
	
	UPROPERTY(BlueprintReadWrite)
	TArray<FString> WeaponNames;
	
	UPROPERTY(BlueprintReadWrite)
	E_TavernSelectionState TavernSelectionState;
};

USTRUCT(BlueprintType)
struct FPlayerData
{
	GENERATED_BODY();
	
	UPROPERTY(BlueprintReadWrite)
	ECLASS Class;
	
	UPROPERTY(BlueprintReadWrite)
	ERARITY Rarity;
	
	UPROPERTY(BlueprintReadWrite)
	TArray<FName> WeaponNames;
	
	UPROPERTY(BlueprintReadWrite)
	TArray<FName> SkillNames;
	
	UPROPERTY(BlueprintReadWrite)
	TMap<FString, int32> ConsumablesNum;
	
	UPROPERTY(BlueprintReadWrite)
	TArray<FString> AppliedMods;
	
	UPROPERTY(BlueprintReadWrite)
    TArray<FString> AppliedTriggers;
	
	UPROPERTY(BlueprintReadWrite)
	TArray<EInteractableKeys> Keys;
};

USTRUCT(BlueprintType)
struct FGameSaveData
{
	GENERATED_BODY();
	
	UPROPERTY(BlueprintReadWrite)
	FTavernGameData TavernData;
	
	UPROPERTY(BlueprintReadWrite)
	int32 CurrentLevel = 0;
	
	UPROPERTY(BlueprintReadWrite)
	FString SlotName;
	
	UPROPERTY(BlueprintReadWrite)
	FDateTime SlotTime;
	
	UPROPERTY(BlueprintReadWrite)
	FPlayerData PlayerData;
	
	UPROPERTY(BlueprintReadWrite)
	int32 ScoreAmountGameLevel;
	
	UPROPERTY(BlueprintReadWrite)
	int32 ScoreAmountTavern;
	
	UPROPERTY(BlueprintReadWrite)
	bool bEnteredGameLevel;
	
	UPROPERTY(BlueprintReadWrite)
	TArray<FName> UnlockedProgressionSkills;
	
	FGameSaveData()
	{
		SlotName = "Сохранение";
		SlotTime = FDateTime::Now();
	}
};

