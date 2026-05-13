// Fill out your copyright notice in the Description page of Project Settings.


#include "TavernSaveComponent.h"

#include "SaveGameData.h"
#include "Kismet/GameplayStatics.h"

void UTavernClassComponent::SetProperties(const FString& NewClassName, const FString& NewRarityName, const FString& NewPose, const bool& NewbIsDestroyed)
{
	Pose = NewPose;
	bIsDestroyed = NewbIsDestroyed;
	if (NewClassName != "")
	{
		bHasClass = true;
		bIsClickable = true;
		ClassName = NewClassName;
		Rarity = NewRarityName;
	}
}

void UTavernClassComponent::SelectClass(bool ShouldBeDestroyed)
{
	if (!ShouldBeDestroyed)
	{
		bIsClickable = false;
	}
	else
	{
		bIsDestroyed = true;
	}
}

FClassActorSaveData UTavernClassComponent::SaveClass()
{
	FClassActorSaveData SaveData;
	
	SaveData.ClassName = ClassName;
	SaveData.RarityName = Rarity;
	SaveData.hasClass = bHasClass;
	SaveData.ActorID = ActorID;
	SaveData.Pose = Pose;
	SaveData.isClikable = bIsClickable;
	SaveData.isDestroyed = bIsDestroyed;
	
	return SaveData;
}

void UTavernClassComponent::LoadClass(const FClassActorSaveData& SaveData)
{
	ClassName = SaveData.ClassName;
	Rarity = SaveData.RarityName;
	Pose = SaveData.Pose;
	ActorID = SaveData.ActorID;
	bHasClass = SaveData.hasClass;
	bIsClickable = SaveData.isClikable;
	bIsDestroyed = SaveData.isDestroyed;
	
	if (bIsDestroyed)
	{
		GetOwner()->Destroy();
	}
}