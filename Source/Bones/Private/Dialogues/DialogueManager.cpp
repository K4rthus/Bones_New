#include "DialogueManager.h"
#include "DialogueSession.h"
#include "DialogueGlobalSubsystem.h"
#include "DialogueLevelSubsystem.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "HAL/PlatformFilemanager.h"
#include "GenericPlatform/GenericPlatformFile.h"
#include "Engine/GameInstance.h"

void UDialogueManager::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    LoadAllDialoguesFromDisk();
}

void UDialogueManager::LoadAllDialoguesFromDisk()
{
    const FString DialoguesDir = FPaths::ProjectContentDir() / TEXT("Dialogues");
    IPlatformFile& PlatformFile = FPlatformFileManager::Get().GetPlatformFile();
    PlatformFile.CreateDirectoryTree(*DialoguesDir);

    TArray<FString> Files;
    PlatformFile.FindFiles(Files, *DialoguesDir, TEXT(".json"));

    for (const FString& FilePath : Files)
    {
        FString JsonString;
        if (!FFileHelper::LoadFileToString(JsonString, *FilePath))
        {
            UE_LOG(LogTemp, Warning, TEXT("Failed to load dialogue file: %s"), *FilePath);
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
            UE_LOG(LogTemp, Error, TEXT("Failed to deserialize JSON from file: %s"), *FilePath);
            continue;
        }

        FDialogueData Data;
        
        if (!JsonObject->TryGetStringField(TEXT("DialogueId"), Data.DialogueId))
        {
            UE_LOG(LogTemp, Error, TEXT("Dialogue file missing 'DialogueId': %s"), *FilePath);
            continue;
        }
        if (!JsonObject->TryGetStringField(TEXT("RootNodeId"), Data.RootNodeId))
        {
            UE_LOG(LogTemp, Error, TEXT("Dialogue '%s' missing 'RootNodeId'"), *Data.DialogueId);
            continue;
        }
        JsonObject->TryGetStringField(TEXT("RepeatRootNodeId"), Data.RepeatRootNodeId);
        JsonObject->TryGetStringField(TEXT("FirstVisitFlag"), Data.FirstVisitFlag);
        JsonObject->TryGetBoolField(TEXT("bSetFlagsGlobal"), Data.bSetFlagsGlobal);

        const TArray<TSharedPtr<FJsonValue>>* NodesArray;
        if (JsonObject->TryGetArrayField(TEXT("Nodes"), NodesArray))
        {
            UE_LOG(LogTemp, Log, TEXT("Nodes array found for dialogue %s, size = %d"), *Data.DialogueId, NodesArray->Num());
            for (const TSharedPtr<FJsonValue>& NodeValue : *NodesArray)
            {
                const TSharedPtr<FJsonObject> NodeObj = NodeValue->AsObject();
                if (!NodeObj.IsValid()) continue;

                FDialogueNode Node;
                if (!NodeObj->TryGetStringField(TEXT("NodeId"), Node.NodeId))
                {
                    UE_LOG(LogTemp, Error, TEXT("Node missing 'NodeId' in dialogue '%s', skipping"), *Data.DialogueId);
                    continue;
                }
                NodeObj->TryGetStringField(TEXT("NPCText"), Node.NPCText);

                const TArray<TSharedPtr<FJsonValue>>* OptionsArray;
                if (NodeObj->TryGetArrayField(TEXT("Options"), OptionsArray))
                {
                    for (const auto& OptValue : *OptionsArray)
                    {
                        const TSharedPtr<FJsonObject> OptObj = OptValue->AsObject();
                        if (!OptObj.IsValid()) continue;

                        FDialogueOption Option;
                        OptObj->TryGetStringField(TEXT("OptionText"), Option.OptionText);
                        OptObj->TryGetStringField(TEXT("NextNodeId"), Option.NextNodeId);
                        OptObj->TryGetBoolField(TEXT("bCanBeTerminal"), Option.bCanBeTerminal);
                        OptObj->TryGetStringField(TEXT("QuestStart"), Option.QuestStartID);
                        OptObj->TryGetStringField(TEXT("QuestComplete"), Option.QuestCompleteID);

                        auto ParseStringArray = [](const TSharedPtr<FJsonObject>& Obj, const FString& Field, TArray<FString>& OutArr)
                        {
                            const TArray<TSharedPtr<FJsonValue>>* Arr;
                            if (Obj->TryGetArrayField(Field, Arr))
                            {
                                for (const auto& Val : *Arr)
                                    OutArr.Add(Val->AsString());
                            }
                        };

                        ParseStringArray(OptObj, TEXT("RequiredFlags"), Option.RequiredFlags);
                        ParseStringArray(OptObj, TEXT("ForbiddenFlags"), Option.ForbiddenFlags);
                        ParseStringArray(OptObj, TEXT("SetFlagsOnSelect"), Option.SetFlagsOnSelect);

                        Node.Options.Add(Option);
                    }
                }
                Data.Nodes.Add(Node);
            }
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("Dialogue '%s' missing 'Nodes' array"), *Data.DialogueId);
            continue;
        }
        
        for (int32 i = 0; i < Data.Nodes.Num(); ++i)
        {
            Data.NodeIndexMap.Add(Data.Nodes[i].NodeId, i);
        }
        
        LoadedDialogues.Add(Data.DialogueId, MoveTemp(Data));
    }
}

const FDialogueData* UDialogueManager::GetDialogueData(const FString& DialogueId) const
{
    return LoadedDialogues.Find(DialogueId);
}

UDialogueSession* UDialogueManager::CreateSession(const FString& DialogueId)
{
    const FDialogueData* Data = GetDialogueData(DialogueId);
    if (!Data)
    {
        UE_LOG(LogTemp, Error, TEXT("CreateSession: No dialogue data for ID '%s'"), *DialogueId);
        return nullptr;
    }

    UDialogueGlobalSubsystem* GlobalSys = GetGameInstance()->GetSubsystem<UDialogueGlobalSubsystem>();
    UDialogueLevelSubsystem* LevelSys = GetWorld()->GetSubsystem<UDialogueLevelSubsystem>();
    if (!GlobalSys || !LevelSys)
    {
        UE_LOG(LogTemp, Error, TEXT("CreateSession: Missing subsystems"));
        return nullptr;
    }

    UDialogueSession* Session = NewObject<UDialogueSession>();
    Session->Initialize(DialogueId, this, GlobalSys, LevelSys);
    return Session;
}