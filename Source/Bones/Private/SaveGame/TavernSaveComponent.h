// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SaveGameData.h"
#include "Components/ActorComponent.h"
#include "TavernSaveComponent.generated.h"

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class BONES_API UTavernClassComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tavern")
	FName ActorID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tavern")
	bool bHasClass = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tavern")
	FString ClassName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tavern")
	FString Rarity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tavern")
	bool bIsClickable = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tavern")
	FString Pose;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tavern")
	bool bIsDestroyed = false;
	
	UFUNCTION(BlueprintCallable, Category = "Tavern")
	void SetProperties(const FString& NewClassName, const FString& NewRarityName, const FString& NewPose, const bool& NewbIsDestroyed);
	
	UFUNCTION(BlueprintCallable, Category = "Tavern")
	void SelectClass(bool ShouldBeDestroyed);
	
	UFUNCTION(BlueprintCallable, Category = "Tavern|Save")
	FClassActorSaveData SaveClass();
	
	UFUNCTION(BlueprintCallable, Category = "Tavern|Save")
	void LoadClass(const FClassActorSaveData& SaveData);
};
