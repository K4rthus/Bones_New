// Fill out your copyright notice in the Description page of Project Settings.


#include "MainSaveGame.h"


void UMainSaveGame::ChangeName(const FString& NewName)
{
	GameSaveData.SlotName = NewName;
	GameSaveData.SlotTime = FDateTime::Now();
}

void UMainSaveGame::LoadGame(const int32& RequiredSaveSlot)
{
	ActiveSaveSlot = RequiredSaveSlot;
}