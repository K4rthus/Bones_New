#pragma once

UENUM(BlueprintType)
enum class ECLASS : uint8
{
	Gunslinger UMETA(DisplayName = "Gunslinger"),
	Tank UMETA(DisplayName = "Tank"),
	Ranger UMETA(DisplayName = "Ranger")
};

UENUM(BlueprintType)
enum class ERARITY : uint8
{
	Common UMETA(DisplayName = "Common"),
	Rare UMETA(DisplayName = "Rare"),
	Epic UMETA(DisplayName = "Epic"),
	Legend UMETA(DisplayName = "Legend"),
};

