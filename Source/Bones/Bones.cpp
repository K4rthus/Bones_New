#include "Bones.h"
#include "Modules/ModuleManager.h"

IMPLEMENT_PRIMARY_GAME_MODULE( FDefaultGameModuleImpl, Bones, "Bones" );

void UBonesGameInstance::PrepareLoadGame(int32 SlotIndex, const FGameSaveData& SaveData)
{
	bIsLoadingGame = true;
	LoadingSlotIndex = SlotIndex;
	PendingLoadData = SaveData;
}

void UBonesGameInstance::ClearPendingLoad()
{
	bIsLoadingGame = false;
	LoadingSlotIndex = -1;
}