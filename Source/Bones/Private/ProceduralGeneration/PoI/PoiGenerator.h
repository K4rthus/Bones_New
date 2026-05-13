// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "../Noise/ZoneGenerator.h"
#include "Components/SplineComponent.h"
#include "PointOfInterest.h"
#include "PoiGenerator.generated.h"

USTRUCT(BlueprintType)
struct FCell
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    EZONE Zone = EZONE::Wasteland;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float DistanceToRoad = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 RadiusSameZone = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float MinDistanceToPoi = 0.0f;

    UPROPERTY()
    bool bOccupied = false;

    float CellScore = 0;
};

USTRUCT(BlueprintType)
struct FPoiSpawnParams
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FString DebugName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FColor DebugColor = FColor::White;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TSubclassOf<APointOfInterest> PointOfInterest;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TArray<EZONE> AllowedZones;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int MaxCount = 2;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float SpawnHeight = 1;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float DIstanceToRoadCoeff = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float OptimalRoad = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float ZoneRadiusCoeff = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float DIstanceToPoiCoeff = 0;
};

class PoiGenerator
{
public:
    PoiGenerator(int InResolution,
                 const std::vector<std::pair<int, int>>& InRoadCells,
                 const std::vector<std::vector<EZONE>>& InZonesGrid);

    TArray<APointOfInterest*> GeneratePOIs(int32 PoiNumber,
                                           TArray<FPoiSpawnParams>& PoiSpawnRules,
                                           UWorld* World);

private:
    int Resolution;
    std::vector<std::pair<int, int>> RoadCells;
    std::vector<std::vector<FCell>> Cells;

    float MaxDistance = 0.0f;
    float MaxRadius = 0.0f;

    void ComputeDistances();
    void ComputeRadius();
};