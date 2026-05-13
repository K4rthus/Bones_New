// Fill out your copyright notice in the Description page of Project Settings.

#include "PoiGenerator.h"
#include "Components/SplineComponent.h"
#include "Engine/World.h"
#include <algorithm>

PoiGenerator::PoiGenerator(int InResolution,
                           const std::vector<std::pair<int, int>>& InRoadCells,
                           const std::vector<std::vector<EZONE>>& InZonesGrid)
    : Resolution(InResolution)
    , RoadCells(InRoadCells)
{
    Cells.resize(Resolution, std::vector<FCell>(Resolution));

    for (int i = 0; i < Resolution; ++i)
    {
        for (int j = 0; j < Resolution; ++j)
        {
            Cells[i][j].Zone = InZonesGrid[i][j];
            Cells[i][j].DistanceToRoad = FLT_MAX;
            Cells[i][j].RadiusSameZone = 0;
            Cells[i][j].MinDistanceToPoi = FLT_MAX;
        }
    }

    ComputeDistances();
    ComputeRadius();
}

void PoiGenerator::ComputeDistances()
{
    MaxDistance = 0.0f;
    const int Step = 20;

    for (int i = 0; i < Resolution; ++i)
    {
        for (int j = 0; j < Resolution; ++j)
        {
            float minDist = FLT_MAX;
            for (size_t r = 0; r < RoadCells.size(); r += Step)
            {
                float dx = static_cast<float>(RoadCells[r].first - i);
                float dy = static_cast<float>(RoadCells[r].second - j);
                float dist = FMath::Sqrt(dx * dx + dy * dy);
                if (dist < minDist) minDist = dist;
            }
            Cells[i][j].DistanceToRoad = minDist;
            if (minDist > MaxDistance)
            {
                MaxDistance = minDist;
            }
        }
    }

    if (MaxDistance > 0.0f)
    {
        for (int i = 0; i < Resolution; i++)
        {
            for (int j = 0; j < Resolution; j++)
            {
                Cells[i][j].DistanceToRoad /= MaxDistance;
            }
        }
    }
}

void PoiGenerator::ComputeRadius()
{
    MaxRadius = 0.0f;

    for (int i = 0; i < Resolution; ++i)
    {
        for (int j = 0; j < Resolution; ++j)
        {
            int radius = 0;
            while (true)
            {
                if (i - radius < 0 || i + radius >= Resolution ||
                    j - radius < 0 || j + radius >= Resolution ||
                    Cells[i - radius][j].Zone != Cells[i][j].Zone ||
                    Cells[i + radius][j].Zone != Cells[i][j].Zone ||
                    Cells[i][j - radius].Zone != Cells[i][j].Zone ||
                    Cells[i][j + radius].Zone != Cells[i][j].Zone)
                {
                    break;
                }
                radius++;
            }
            Cells[i][j].RadiusSameZone = radius;
            if (radius > MaxRadius)
            {
                MaxRadius = static_cast<float>(radius);
            }
        }
    }

    if (MaxRadius > 0.0f)
    {
        for (int i = 0; i < Resolution; i++)
        {
            for (int j = 0; j < Resolution; j++)
            {
                Cells[i][j].RadiusSameZone /= MaxRadius;
            }
        }
    }
}

TArray<APointOfInterest*> PoiGenerator::GeneratePOIs(int32 PoiNumber,
                                                      TArray<FPoiSpawnParams>& PoiSpawnRules,
                                                      UWorld* World)
{
    TArray<APointOfInterest*> Result;
    Result.Reserve(PoiNumber);

    TArray<FPoiSpawnParams> Rules = PoiSpawnRules;

    for (int i = 0; i < Resolution; ++i)
        for (int j = 0; j < Resolution; ++j)
        {
            Cells[i][j].MinDistanceToPoi = FLT_MAX;
            Cells[i][j].bOccupied = false;
        }

    const float MinDistanceBetweenPOIs = 100.0f;

    int32 totalSpawned = 0;
    int32 attempts = 0;
    const int32 MaxAttempts = PoiNumber * 3;

    while (totalSpawned < PoiNumber && attempts < MaxAttempts && Rules.Num() > 0)
    {
        attempts++;

        float weightSum = 0.0f;
        for (const FPoiSpawnParams& Rule : Rules)
        {
            if (Rule.MaxCount > 0)
                weightSum += Rule.SpawnHeight;
        }

        if (weightSum <= 0.0f) break;

        float randVal = FMath::FRandRange(0.0f, weightSum);
        int32 ruleIdx = -1;
        for (int32 idx = 0; idx < Rules.Num(); idx++)
        {
            if (Rules[idx].MaxCount <= 0) continue;
            
            randVal -= Rules[idx].SpawnHeight;
            if (randVal <= 0.0f)
            {
                ruleIdx = idx;
                break;
            }
        }
        if (ruleIdx == -1) continue;

        FPoiSpawnParams& Rule = Rules[ruleIdx];

        float bestScore = -FLT_MAX;
        int bestX = -1, bestY = -1;

        UE_LOG(LogTemp, Log, TEXT("Попытка %d: Правило спавна с именем '%s'"), attempts, *Rule.DebugName);

        for (int x = Resolution / 20; x < Resolution - Resolution / 20; x++)
        {
            for (int y = Resolution / 20; y < Resolution - Resolution / 20; y++)
            {
                float roadValue = 1.0f - FMath::Abs(Cells[x][y].DistanceToRoad - Rule.OptimalRoad);
                roadValue = FMath::Clamp(roadValue, 0.0f, 1.0f);
                
                float radiusValue = Cells[x][y].RadiusSameZone;
                
                float poiValue = 1.0f;
                if (Cells[x][y].MinDistanceToPoi < FLT_MAX)
                {
                    poiValue = FMath::Min(1.0f, Cells[x][y].MinDistanceToPoi / MinDistanceBetweenPOIs);
                }

                float score = Rule.DIstanceToRoadCoeff * roadValue +
                              Rule.ZoneRadiusCoeff * radiusValue +
                              Rule.DIstanceToPoiCoeff * poiValue;

                if (score > bestScore)
                {
                    bestScore = score;
                    bestX = x;
                    bestY = y;
                }
            }
        }

        if (bestX == -1)
        {
            UE_LOG(LogTemp, Warning, TEXT("  Не нашли точки для спавна точки интереса"));
            Rules.RemoveAt(ruleIdx);
            continue;
        }

        APointOfInterest* Poi = World->SpawnActor<APointOfInterest>(
                                                                    Rule.PointOfInterest,
                                                                    FVector::ZeroVector,
                                                                    FRotator::ZeroRotator);
        if (Poi)
        {
            Poi->Indices = {bestX, bestY};
            Result.Add(Poi);
            totalSpawned++;
            Rule.MaxCount--;
            if (Rule.MaxCount <= 0)
            {
                Rules.RemoveAt(ruleIdx);
            }

            Cells[bestX][bestY].bOccupied = true;

            for (int x = 0; x < Resolution; x++)
            {
                for (int y = 0; y < Resolution; y++)
                {
                    float dist = FMath::Sqrt(FMath::Pow(x - bestX, 2.0f) + FMath::Pow(y - bestY, 2.0f));
                    if (dist < Cells[x][y].MinDistanceToPoi)
                        Cells[x][y].MinDistanceToPoi = dist;
                }
            }

            UE_LOG(LogTemp, Log, TEXT("  Спавн точки интереса на координатах (%d, %d)."), bestX, bestY);
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("  При спавне произошла ошибка"));
            Rules.RemoveAt(ruleIdx);
        }
    }

    UE_LOG(LogTemp, Log, TEXT("Генерация точек интереса окончена"));
    return Result;
}