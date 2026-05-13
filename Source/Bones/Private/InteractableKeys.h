#pragma once

#include "UObject/UnrealType.h"
#include "InteractableKeys.generated.h"

UENUM(BlueprintType)
enum class EInteractableKeys : uint8
{
    Key_Generic_Storage UMETA(DisplayName = "Ключ от склада"),
    Key_Generic_Safe UMETA(DisplayName = "Ключ от сейфа"),
    Key_AccessCard_Low UMETA(DisplayName = "Карта доступа (низкий уровень)"),
    Key_AccessCard_Medium UMETA(DisplayName = "Карта доступа (средний уровень)"),
    Key_AccessCard_High UMETA(DisplayName = "Карта доступа (высокий уровень)"),
	
    Key_Spore_Container UMETA(DisplayName = "Ключ от контейнера (овраг)"),
    Key_Spore_Alcove UMETA(DisplayName = "Ключ от ниши с умением"),
    Key_Spore_HiddenCache UMETA(DisplayName = "Ключ от тайника (овраг)"),
	
    Key_Rusty_Cabin UMETA(DisplayName = "Ключ от кабины локомотива"),
    Key_Rusty_WeaponLocker UMETA(DisplayName = "Ключ от оружейного шкафа"),
    Key_Rusty_CraneKey UMETA(DisplayName = "Ключ от крана"),
	
    Key_Hospital_Pharmacy UMETA(DisplayName = "Ключ от аптеки"),
    Key_Hospital_ChiefOffice UMETA(DisplayName = "Ключ от кабинета главврача"),
    Key_Hospital_StaffRoom UMETA(DisplayName = "Ключ от персоналки"),
};

UCLASS()
class BONES_API UInteractableKeysLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category = "Utilities")
	static FString GetKeyDisplayName(EInteractableKeys Key);
};