// Fill out your copyright notice in the Description page of Project Settings.

#include "ZoneGenerator.h"
#include "Math/UnrealMathUtility.h"
#include <cmath>
#include <queue>
#include <algorithm>

ZoneGenerator::ZoneGenerator(int Width, int Height, int Resolution, int Seed)
    : Width(Width)
    , Height(Height)
    , Resolution(Resolution)
{
    Generator1 = std::make_unique<NoiseGenerator>(Seed);
    Generator2 = std::make_unique<NoiseGenerator>(Seed + 1000);
    Generator3 = std::make_unique<NoiseGenerator>(Seed + 2000);

    ZonesGrid.resize(Resolution, std::vector<EZONE>(Resolution, EZONE::Wasteland));
    WeightsGrid.resize(Resolution, std::vector<float>(Resolution, 0.0f));
    ChaosLayer.resize(Resolution, std::vector<double>(Resolution));
    NativeLayer.resize(Resolution, std::vector<double>(Resolution));
    VillageLayer.resize(Resolution, std::vector<double>(Resolution));
}

void ZoneGenerator::NormalizeLayer(std::vector<std::vector<double>>& Layer)
{
    double minVal = Layer[0][0];
    double maxVal = Layer[0][0];

    for (int i = 0; i < Resolution; i++)
    {
        for (int j = 0; j < Resolution; j++)
        {
            minVal = std::min(minVal, Layer[i][j]);
            maxVal = std::max(maxVal, Layer[i][j]);
        }
    }

    double range = maxVal - minVal;
    if (range < 1e-10)
    {
        for (int i = 0; i < Resolution; i++)
        {
            for (int j = 0; j < Resolution; j++)
            {
                Layer[i][j] = 0.5;
            }
        }
        return;
    }

    for (int i = 0; i < Resolution; i++)
    {
        for (int j = 0; j < Resolution; j++)
        {
            Layer[i][j] = (Layer[i][j] - minVal) / range;
        }
    }
}

void ZoneGenerator::GenerateZoneLayers()
{
    const double Scale = 4.0;

    for (int i = 0; i < Resolution; i++)
    {
        for (int j = 0; j < Resolution; j++)
        {
            double ni = (static_cast<double>(i) / Resolution) * Scale;
            double nj = (static_cast<double>(j) / Resolution) * Scale;

            double noise1 = Generator1->PerlinNoise(ni * 0.5, nj * 0.5, 5, 0.6);
            ChaosLayer[i][j] = noise1;

            double noise2 = Generator2->PerlinNoise(ni * 0.8 + 2.0, nj * 0.5 + 1.0, 5, 0.5);
            NativeLayer[i][j] = noise2;

            double noise3 = Generator3->PerlinNoise(ni * 1.2 + 3.0, nj * 0.8 + 2.0, 6, 0.4);
            VillageLayer[i][j] = noise3;
        }
    }

    NormalizeLayer(ChaosLayer);
    NormalizeLayer(NativeLayer);
    NormalizeLayer(VillageLayer);
}

void ZoneGenerator::CombineZoneLayers()
{
    for (int i = 0; i < Resolution; ++i)
    {
        for (int j = 0; j < Resolution; ++j)
        {
            double c = ChaosLayer[i][j];
            double n = NativeLayer[i][j];
            double v = VillageLayer[i][j];
            EZONE zone;
            float weight;

            if (c < 0.1)
            {
                zone = EZONE::ChaosZone;
                weight = 50.0f;
            }
            else if (c < 0.2)
            {
                zone = EZONE::ChaosWasteland;
                weight = 20.0f;
            }
            else if (n < 0.1)
            {
                zone = EZONE::Meadow;
                weight = 5.0f;
            }
            else if (n < 0.25)
            {
                zone = EZONE::DeepForest;
                weight = 1.0f;
            }
            else if (n < 0.5)
            {
                zone = EZONE::Forest;
                weight = 2.0f;
            }
            else if (v < 0.35)
            {
                zone = EZONE::Village;
                weight = 0.5f;
            }
            else if (v < 0.55)
            {
                zone = EZONE::Farmland;
                weight = 0.5f;
            }
            else
            {
                zone = EZONE::Wasteland;
                weight = 10.0f;
            }

            WeightsGrid[i][j] = weight;
            ZonesGrid[i][j] = zone;
        }
    }
}

EZONE ZoneGenerator::GetZone(double X, double Y) const
{
    double nx = X / Width;
    double ny = Y / Height;

    if (nx < 0.0 || nx >= 1.0 || ny < 0.0 || ny >= 1.0)
    {
        return EZONE::Wasteland;
    }

    int ix = static_cast<int>(nx * Resolution);
    int iy = static_cast<int>(ny * Resolution);
    ix = FMath::Clamp(ix, 0, Resolution - 1);
    iy = FMath::Clamp(iy, 0, Resolution - 1);

    return ZonesGrid[iy][ix];
}

EZONE ZoneGenerator::GetZoneByIndex(int X, int Y) const
{
    if (X >= 0 && X < Resolution && Y >= 0 && Y < Resolution)
        return ZonesGrid[Y][X];
    return EZONE::Wasteland;
}

TArray<FVector> ZoneGenerator::FindPath(int StartX, int StartY, int EndX, int EndY)
{
    UE_LOG(LogTemp, Log, TEXT("Начинаем поиск пути для главной дороги"));
    TArray<FVector> result;

    if (StartX < 0 || StartX >= Resolution || StartY < 0 || StartY >= Resolution ||
        EndX < 0 || EndX >= Resolution || EndY < 0 || EndY >= Resolution)
        return result;

    std::priority_queue<FPathNode, std::vector<FPathNode>, std::greater<FPathNode>> openSet;
    std::vector<std::vector<bool>> closed(Resolution, std::vector<bool>(Resolution, false));
    std::vector<std::vector<FPathNode*>> nodes(Resolution, std::vector<FPathNode*>(Resolution, nullptr));

    FPathNode* startNode = new FPathNode{StartX, StartY, 0.0f, Heuristic(StartX, StartY, EndX, EndY), nullptr};
    nodes[StartX][StartY] = startNode;
    openSet.push(*startNode);

    const int Dx[8] = {-1, 0, 1, -1, 1, -1, 0, 1};
    const int Dy[8] = {-1, -1, -1, 0, 0, 1, 1, 1};

    while (!openSet.empty())
    {
        FPathNode current = openSet.top();
        openSet.pop();

        if (closed[current.X][current.Y])
        {
            continue;
        }
        closed[current.X][current.Y] = true;

        if (current.X == EndX && current.Y == EndY)
        {
            FPathNode* node = nodes[current.X][current.Y];
            while (node != nullptr)
            {
                result.Add(FVector(node->X, node->Y, 0.0f));
                node = node->Parent;
            }
            Algo::Reverse(result);
            break;
        }

        for (int i = 0; i < 8; i++)
        {
            int nx = current.X + Dx[i];
            int ny = current.Y + Dy[i];

            if (nx < 0 || nx >= Resolution || ny < 0 || ny >= Resolution)
                continue;
            if (closed[nx][ny])
                continue;

            float stepCost = (Dx[i] != 0 && Dy[i] != 0) ? 1.414f : 1.0f;
            float newGCost = current.GCost + stepCost * WeightsGrid[nx][ny];

            FPathNode* neighbor = nodes[nx][ny];
            if (neighbor == nullptr)
            {
                neighbor = new FPathNode{nx, ny, newGCost, Heuristic(nx, ny, EndX, EndY), nodes[current.X][current.Y]};
                nodes[nx][ny] = neighbor;
                openSet.push(*neighbor);
            }
            else if (newGCost < neighbor->GCost)
            {
                neighbor->GCost = newGCost;
                neighbor->Parent = nodes[current.X][current.Y];
                openSet.push(*neighbor);
            }
        }
    }

    for (int i = 0; i < Resolution; i++)
    {
        for (int j = 0; j < Resolution; j++)
        {
            delete nodes[i][j];
        }
    }

    return result;
}

TArray<FVector> ZoneGenerator::FindRandomBorderPath()
{
    int startY = FMath::RandRange(0, Resolution - 1);
    int endY   = FMath::RandRange(0, Resolution - 1);
    return FindPath(0, startY, Resolution - 1, endY);
}

float ZoneGenerator::Heuristic(int X, int Y, int TargetX, int TargetY) const
{
    float dx = static_cast<float>(X - TargetX);
    float dy = static_cast<float>(Y - TargetY);
    return FMath::Sqrt(dx * dx + dy * dy);
}

TArray<ZoneParams> ZoneGenerator::GetZoneParams(float CellArea)
{
    std::vector<ZoneParams> result;
    std::vector<std::vector<bool>> visited(Resolution, std::vector<bool>(Resolution, false));

    for (int x = 0; x < Resolution; x++)
    {
        for (int y = 0; y < Resolution; y++)
        {
            if (visited[y][x])
                continue;

            EZONE currentZone = ZonesGrid[y][x];
            std::queue<std::pair<int, int>> queue;
            queue.push({x, y});
            visited[y][x] = true;
            std::vector<std::pair<int, int>> cells;
            cells.push_back({x, y});

            int areaCells = 0;
            FVector centerSum = FVector::ZeroVector;

            while (!queue.empty())
            {
                auto cell = queue.front();
                queue.pop();
                int cx = cell.first;
                int cy = cell.second;

                ++areaCells;
                centerSum += FVector(cx, cy, 0.0f);

                const int Dx[4] = {1, -1, 0, 0};
                const int Dy[4] = {0, 0, 1, -1};
                for (int d = 0; d < 4; ++d)
                {
                    int nx = cx + Dx[d];
                    int ny = cy + Dy[d];
                    if (nx >= 0 && nx < Resolution && ny >= 0 && ny < Resolution &&
                        !visited[ny][nx] && ZonesGrid[ny][nx] == currentZone)
                    {
                        visited[ny][nx] = true;
                        queue.push({nx, ny});
                        cells.push_back({nx, ny});
                    }
                }
            }

            ZoneParams params;
            params.Zone = currentZone;
            params.Area = areaCells * CellArea;
            params.Center = centerSum / static_cast<float>(areaCells);
            params.cells = std::move(cells);

            if (params.Area >= 100000.0f)
                result.push_back(std::move(params));
        }
    }

    TArray<ZoneParams> resultArray;
    resultArray.Reserve(result.size());
    for (auto& p : result)
        resultArray.Add(std::move(p));

    UE_LOG(LogTemp, Log, TEXT("ZoneGenerator: найдено %d зон"), resultArray.Num());
    return resultArray;
}