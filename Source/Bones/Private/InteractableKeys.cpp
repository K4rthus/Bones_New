#include "InteractableKeys.h"

FString UInteractableKeysLibrary::GetKeyDisplayName(EInteractableKeys Key)
{
	switch (Key)
	{
	case EInteractableKeys::Key_Generic_Storage:
		return TEXT("Ключ от склада");
	case EInteractableKeys::Key_Generic_Safe:
		return TEXT("Ключ от сейфа");
	case EInteractableKeys::Key_AccessCard_Low:
		return TEXT("Карта доступа (низкий уровень)");
	case EInteractableKeys::Key_AccessCard_Medium:
		return TEXT("Карта доступа (средний уровень)");
	case EInteractableKeys::Key_AccessCard_High:
		return TEXT("Карта доступа (высокий уровень)");
	case EInteractableKeys::Key_Spore_Container:
		return TEXT("Ключ от контейнера (овраг)");
	case EInteractableKeys::Key_Spore_Alcove:
		return TEXT("Ключ от ниши с умением");
	case EInteractableKeys::Key_Spore_HiddenCache:
		return TEXT("Ключ от тайника (овраг)");
	case EInteractableKeys::Key_Rusty_Cabin:
		return TEXT("Ключ от кабины локомотива");
	case EInteractableKeys::Key_Rusty_WeaponLocker:
		return TEXT("Ключ от оружейного шкафа");
	case EInteractableKeys::Key_Rusty_CraneKey:
		return TEXT("Ключ от крана");
	case EInteractableKeys::Key_Hospital_Pharmacy:
		return TEXT("Ключ от аптеки");
	case EInteractableKeys::Key_Hospital_ChiefOffice:
		return TEXT("Ключ от кабинета главврача");
	case EInteractableKeys::Key_Hospital_StaffRoom:
		return TEXT("Ключ от персоналки");
	default:
		return FString();
	}
}