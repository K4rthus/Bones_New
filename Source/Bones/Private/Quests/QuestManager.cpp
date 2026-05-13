#include "QuestManager.h"
#include "QuestGlobalSubsystem.h"
#include "QuestLevelSubsystem.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "HAL/PlatformFilemanager.h"
#include "GenericPlatform/GenericPlatformFile.h"
#include "Engine/GameInstance.h"
#include "GameFramework/PlayerController.h"
#include "ExperienceInterface.h"
#include "InteractableKeys.h"
#include "KeyReceiverInterface.h"
#include "Kismet/GameplayStatics.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"

void UQuestManager::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	LoadAllQuestsFromDisk();
	
	GlobalSubsystem = GetGameInstance()->GetSubsystem<UQuestGlobalSubsystem>();
}

void UQuestManager::LoadAllQuestsFromDisk()
{
	const FString QuestsDir = FPaths::ProjectContentDir() / TEXT("Quests");
	IPlatformFile& PlatformFile = FPlatformFileManager::Get().GetPlatformFile();
	PlatformFile.CreateDirectoryTree(*QuestsDir);
	
	TArray<FString> Files;
	PlatformFile.FindFiles(Files, *QuestsDir, TEXT(".json"));
	
	for (const FString& FilePath : Files)
	{
		FString JsonString;
		if (!FFileHelper::LoadFileToString(JsonString, *FilePath))
		{
			UE_LOG(LogTemp, Warning, TEXT("Failed to load quest file: %s"), *FilePath);
			continue;
		}
		
		if (JsonString.StartsWith(TEXT("\uFEFF")))
		{
			JsonString.RightChopInline(1);
		}
		
		TSharedPtr<FJsonObject> JsonObject;
		TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonString);
		if (!FJsonSerializer::Deserialize(Reader, JsonObject) || !JsonObject.IsValid())
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to deserialize quest JSON from file: %s"), *FilePath);
			continue;
		}
		
		FQuestData Data;
		if (!JsonObject->TryGetStringField(TEXT("QuestID"), Data.QuestID))
		{
			UE_LOG(LogTemp, Error, TEXT("Quest file missing 'QuestID': %s"), *FilePath);
			continue;
		}
		JsonObject->TryGetStringField(TEXT("Title"), Data.Title);
		JsonObject->TryGetBoolField(TEXT("bGlobal"), Data.bGlobal);
		JsonObject->TryGetNumberField(TEXT("ExpReward"), Data.ExpReward);
		
		TArray<FString> Keys;
		JsonObject->TryGetStringArrayField(TEXT("KeyReward"), Keys);
		for (const FString& KeyStr : Keys)
			Data.KeyReward.Add(KeyStr);
		
		JsonObject->TryGetStringField(TEXT("TurnInText"), Data.TurnInText);
		JsonObject->TryGetStringField(TEXT("TurnInDialogueID"), Data.TurnInDialogueID);
		
		const TArray<TSharedPtr<FJsonValue>>* ObjectivesArray;
		if (JsonObject->TryGetArrayField(TEXT("Objectives"), ObjectivesArray))
		{
			for (const auto& ObjValue : *ObjectivesArray)
			{
				const TSharedPtr<FJsonObject> Obj = ObjValue->AsObject();
				if (!Obj.IsValid()) continue;
				
				FQuestObjective Objective;
				FString TypeStr;
				if (Obj->TryGetStringField(TEXT("Type"), TypeStr))
				{
					if (TypeStr == "Kill") Objective.Type = EQuestObjectiveType::Kill;
					else if (TypeStr == "Collect") Objective.Type = EQuestObjectiveType::Collect;
					else if (TypeStr == "TalkTo") Objective.Type = EQuestObjectiveType::TalkTo;
				}
				Obj->TryGetStringField(TEXT("TargetID"), Objective.TargetID);
				Obj->TryGetNumberField(TEXT("RequiredCount"), Objective.RequiredCount);
				Data.Objectives.Add(Objective);
			}
		}
		
		LoadedQuests.Add(Data.QuestID, Data);
	}
}

const FQuestData* UQuestManager::GetQuestData(const FString& QuestID) const
{
	return LoadedQuests.Find(QuestID);
}

bool UQuestManager::StartQuest(const FString& QuestID)
{
	const FQuestData* Data = GetQuestData(QuestID);
	if (!Data) return false;

	if (FindActiveQuest(QuestID)) return false;

	FQuestProgress Progress;
	Progress.Init(*Data);

	if (Data->bGlobal)
	{
		if (GlobalSubsystem)
			GlobalSubsystem->GlobalQuestProgress.Add(QuestID, Progress);
	}
	else
	{
		UQuestLevelSubsystem* LevelSubsystem = GetWorld()->GetSubsystem<UQuestLevelSubsystem>();
		if (LevelSubsystem)
			LevelSubsystem->LevelQuestProgress.Add(QuestID, Progress);
	}

	UE_LOG(LogTemp, Log, TEXT("Quest started: %s"), *QuestID);
	OnQuestStarted.Broadcast(QuestID);
	return true;
}

void UQuestManager::ProcessMapForType(EQuestObjectiveType Type, const FString& TargetID)
{
	UE_LOG(LogTemp, Warning, TEXT("ProcessMapForType: Type=%d, TargetID=%s"), (int32)Type, *TargetID);
    TArray<FString> QuestsToComplete;

    auto ProcessMap = [&](TMap<FString, FQuestProgress>& Map)
    {
        for (auto& Pair : Map)
        {
            if (Pair.Value.bCompleted) continue;
            const FQuestData* Data = GetQuestData(Pair.Key);
            if (!Data) continue;

            for (int32 i = 0; i < Data->Objectives.Num(); ++i)
            {
                const FQuestObjective& Obj = Data->Objectives[i];
                if (Obj.Type == Type && Obj.TargetID == TargetID)
                {
                    int32& Progress = Pair.Value.ObjectiveProgress[i];
                    if (Progress < Obj.RequiredCount)
                    {
                        ++Progress;

                        bool bAllDone = true;
                        for (int32 j = 0; j < Data->Objectives.Num(); ++j)
                        {
                            if (Pair.Value.ObjectiveProgress[j] < Data->Objectives[j].RequiredCount)
                            {
                                bAllDone = false;
                                break;
                            }
                        }
                        if (bAllDone)
                        {
                            Pair.Value.bReadyToTurnIn = true;
                            OnQuestUpdated.Broadcast(Pair.Key);
                        }
                    }
                }
            }
        }
    };

    if (GlobalSubsystem)
        ProcessMap(GlobalSubsystem->GlobalQuestProgress);

    UQuestLevelSubsystem* LevelSubsystem = GetWorld()->GetSubsystem<UQuestLevelSubsystem>();
    if (LevelSubsystem)
        ProcessMap(LevelSubsystem->LevelQuestProgress);
}

void UQuestManager::OnEnemyKilled(const FString& EnemyType)
{
	ProcessMapForType(EQuestObjectiveType::Kill, EnemyType);
}

void UQuestManager::OnItemCollected(const FString& ItemID)
{
	ProcessMapForType(EQuestObjectiveType::Collect, ItemID);
}

void UQuestManager::OnTalkToNPC(const FString& NPC_ID)
{
	UE_LOG(LogTemp, Warning, TEXT("OnTalkToNPC called: %s"), *NPC_ID);
	ProcessMapForType(EQuestObjectiveType::TalkTo, NPC_ID);
}

FQuestProgress* UQuestManager::FindActiveQuest(const FString& QuestID)
{
	if (GlobalSubsystem)
	{
		FQuestProgress* Found = GlobalSubsystem->GlobalQuestProgress.Find(QuestID);
		if (Found) return Found;
	}
	
	UQuestLevelSubsystem* LevelSubsystem = GetWorld()->GetSubsystem<UQuestLevelSubsystem>();
	if (LevelSubsystem)
	{
		return LevelSubsystem->LevelQuestProgress.Find(QuestID);
	}
	return nullptr;
}

bool UQuestManager::CompleteQuest(const FString& QuestID)
{
	const FQuestData* Data = GetQuestData(QuestID);
	if (!Data) return false;

	FQuestProgress* Progress = FindActiveQuest(QuestID);
	if (!Progress || Progress->bCompleted) return false;

	Progress->bCompleted = true;
	
	if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
	{
		if (APawn* Pawn = PC->GetPawn())
		{
			if (UClass* PawnClass = Pawn->GetClass())
			{
				if (PawnClass->ImplementsInterface(UExperienceInterface::StaticClass()))
				{
					IExperienceInterface::Execute_AddExperience(Pawn, Data->ExpReward);
				}
			}
		}
	}
	
	if (Data->KeyReward.Num() > 0)
	{
		if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
		{
			if (APawn* Pawn = PC->GetPawn())
			{
				if (Pawn->GetClass()->ImplementsInterface(UKeyReceiverInterface::StaticClass()))
				{
					TArray<EInteractableKeys> EnumKeys;
					for (const FString& KeyStr : Data->KeyReward)
					{
						if (const UEnum* EnumPtr = StaticEnum<EInteractableKeys>())
						{
							int64 EnumVal = EnumPtr->GetValueByNameString(KeyStr);
							if (EnumVal != INDEX_NONE)
								EnumKeys.Add(static_cast<EInteractableKeys>(EnumVal));
						}
					}
					if (EnumKeys.Num() > 0)
						IKeyReceiverInterface::Execute_AddKeys(Pawn, EnumKeys);
				}
			}
		}
	}
	
	if (Data->bGlobal)
	{
		if (GlobalSubsystem)
			GlobalSubsystem->GlobalQuestProgress.Remove(QuestID);
	}
	else
	{
		if (UQuestLevelSubsystem* LevelSubsystem = GetWorld()->GetSubsystem<UQuestLevelSubsystem>())
		{
			LevelSubsystem->LevelQuestProgress.Remove(QuestID);
		}
	}
	
	OnQuestCompleted.Broadcast(QuestID);

	UE_LOG(LogTemp, Log, TEXT("Quest complete: %s"), *QuestID);
	return true;
}

TArray<FQuestProgress> UQuestManager::GetActiveQuests() const
{
	TArray<FQuestProgress> Result;
	if (GlobalSubsystem)
	{
		for (auto& Pair : GlobalSubsystem->GlobalQuestProgress)
			if (!Pair.Value.bCompleted)
				Result.Add(Pair.Value);
	}

	UQuestLevelSubsystem* LevelSubsystem = GetWorld()->GetSubsystem<UQuestLevelSubsystem>();
	if (LevelSubsystem)
	{
		for (auto& Pair : LevelSubsystem->LevelQuestProgress)
			if (!Pair.Value.bCompleted)
				Result.Add(Pair.Value);
	}
	return Result;
}

bool UQuestManager::TryTurnInQuest(const FString& QuestID, const FString& DialogueID)
{
	FQuestProgress* Progress = FindActiveQuest(QuestID);
	if (!Progress || !Progress->bReadyToTurnIn)
		return false;

	const FQuestData* Data = GetQuestData(QuestID);
	if (!Data || Data->TurnInDialogueID != DialogueID)
		return false;
	
	return CompleteQuest(QuestID);
}