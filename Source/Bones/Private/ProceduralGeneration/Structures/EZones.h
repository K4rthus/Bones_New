// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EZones.generated.h"

UENUM(BlueprintType)
enum class EZONE : uint8
{
	ChaosCenter UMETA(DisplayName = "ChaosCenter"),
	ChaosZone UMETA(DisplayName = "ChaosZone"),
	ChaosWasteland UMETA(DisplayName = "ChaosWasteland"),
	DeepForest UMETA(DisplayName = "DeepForest"),
	Forest UMETA(DisplayName = "Forest"),
	Farmland UMETA(DisplayName = "Farmland"),
	Village UMETA(DisplayName = "Village"),
	Meadow UMETA(DisplayName = "Meadow"),
	Wasteland UMETA(DisplayName = "Wasteland"),
	MainRoad UMETA(DisplayName = "MainRoad")
};


