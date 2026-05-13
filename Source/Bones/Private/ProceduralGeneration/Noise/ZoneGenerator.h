// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include <memory>
#include <vector>
#include "NoiseGenerator.h"
#include "ProceduralGeneration/PoI/ZoneParams.h"
#include "ProceduralGeneration/Structures/EZones.h"

struct FPathNode
{
    int X, Y;
    float GCost;      // стоимость от старта
    float HCost;      // эвристика до цели
    float FCost() const { return GCost + HCost; }
    FPathNode* Parent;

    bool operator>(const FPathNode& Other) const { return FCost() > Other.FCost(); }
};

class ZoneGenerator
{
public:
    ZoneGenerator(int Width, int Height, int Resolution, int Seed);

    void NormalizeLayer(std::vector<std::vector<double>>& Layer);
    void GenerateZoneLayers();
    void CombineZoneLayers();

    EZONE GetZone(double X, double Y) const;
    EZONE GetZoneByIndex(int X, int Y) const;

    double GetChaosLayer(int X, int Y) const { return ChaosLayer[Y][X]; }
    double GetNativeLayer(int X, int Y) const { return NativeLayer[Y][X]; }
    double GetVillageLayer(int X, int Y) const { return VillageLayer[Y][X]; }

    int GetResolution() const { return Resolution; }
    const std::vector<std::vector<EZONE>>& GetZoneGrid() const { return ZonesGrid; }
    const std::vector<std::vector<float>>& GetWeightsGrid() const { return WeightsGrid; }

    TArray<FVector> FindPath(int StartX, int StartY, int EndX, int EndY);
    TArray<FVector> FindRandomBorderPath();
    float Heuristic(int X, int Y, int TargetX, int TargetY) const;

    TArray<ZoneParams> GetZoneParams(float CellSize);

private:
    int Width;
    int Height;
    int Resolution;

    std::unique_ptr<NoiseGenerator> Generator1;
    std::unique_ptr<NoiseGenerator> Generator2;
    std::unique_ptr<NoiseGenerator> Generator3;

    std::vector<std::vector<EZONE>> ZonesGrid;
    std::vector<std::vector<float>> WeightsGrid;

    std::vector<std::vector<double>> ChaosLayer;
    std::vector<std::vector<double>> NativeLayer;
    std::vector<std::vector<double>> VillageLayer;
};