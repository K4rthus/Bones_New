// Fill out your copyright notice in the Description page of Project Settings.

#include "CityGenerator.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Landscape.h"
#include "LandscapeInfo.h"
#include "LandscapeDataAccess.h"
#include "LandscapeLayerInfoObject.h"
#include "Components/SplineComponent.h"
#include "Components/SplineMeshComponent.h"
#include <algorithm>

#if WITH_EDITOR
#include "LandscapeEdit.h"
#endif

void ACityGenerator::BeginPlay()
{
    Super::BeginPlay();
}

void ACityGenerator::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    ZoneGen.reset();
    PoiGen.reset();
    Super::EndPlay(EndPlayReason);
}

ACityGenerator::ACityGenerator()
{
    PrimaryActorTick.bCanEverTick = false;
    ZoneGen = nullptr;
    PoiGen = nullptr;
    TargetLandscape = nullptr;
    bHeightBufferDirty = false;
    bLayerBufferDirty = false;
}

///////////////////////////////////////////////////////////////// Основная генерация
void ACityGenerator::Generate()
{
#if WITH_EDITOR
    UE_LOG(LogTemp, Log, TEXT("1/11. Начало генерации уровня"));
    if (!TargetLandscape)
    {
        UE_LOG(LogTemp, Warning, TEXT("Ландшафт не найден"));
        return;
    }
    
    auto b = TargetLandscape->GetComponentsBoundingBox();

    FBox box = TargetLandscape->GetComponentsBoundingBox();
    float size = box.GetSize().X;
    CellSize = size / Resolution;

    ULandscapeInfo* info = TargetLandscape->GetLandscapeInfo();
    int32 minX, minY, maxX, maxY;
    info->GetLandscapeExtent(minX, minY, maxX, maxY);
    ZoneGen = std::make_unique<ZoneGenerator>(maxX - minX + 1, maxY - minY + 1, Resolution, Seed);
    ZoneGen->GenerateZoneLayers();
    ZoneGen->CombineZoneLayers();
    ComputeSmoothedAmplitude();

    if (LandscapeMaterial && TargetLandscape)
    {
        TargetLandscape->LandscapeMaterial = LandscapeMaterial;
    }

    InitHeightBuffer();
    UE_LOG(LogTemp, Log, TEXT("2/11. Буфер высот инициализирован"));

    GenerateBaseHeights();
    bHeightBufferDirty = true;
    UE_LOG(LogTemp, Log, TEXT("3/11. Базовый рельеф сгенерирован"));

    if (bGenerateRoad)
    {
        PrepareRoadSpline();
        UE_LOG(LogTemp, Log, TEXT("4/11. Временный сплайн дороги создан"));
    }
    else
    {
        UE_LOG(LogTemp, Log, TEXT("4/11. Генерация дороги отключена"));
    }

    if (bGenerateRoad && bAlignLandscapeToRoad && CurrentRoadSpline)
    {
        ApplySplineToHeightBuffer(CurrentRoadSpline, RoadHeightOffset);
        UE_LOG(LogTemp, Log, TEXT("5/11. Дорога применена к буферу высот"));
    }
    else
    {
        UE_LOG(LogTemp, Log, TEXT("5/11. Выравнивание ландшафта под дорогу отключено"));
    }

    if (bGeneratePointOfInterest)
    {
        std::vector<std::pair<int, int>> roadVector;
        roadVector.reserve(RoadIndices.Num());
        for (const auto& idx : RoadIndices)
            roadVector.push_back({idx.first, idx.second});

        for (auto& poi : POIs)
            poi->Destroy();
        POIs.Empty();

        PoiGen = std::make_unique<PoiGenerator>(Resolution, roadVector, ZoneGen->GetZoneGrid());
        POIs = PoiGen->GeneratePOIs(PoiNumber, AllowedPoints, GetWorld());

        for (APointOfInterest* poi : POIs)
        {
            if (poi)
            {
                FVector worldPos = GetWorldCoordinates(poi->Indices.first, poi->Indices.second);
                poi->SetActorLocation(worldPos);
                if (poi->Spline)
                {
                    poi->Spline->UpdateSpline();
                    poi->Spline->UpdateBounds();
                    ApplyPolygonToHeightBuffer(poi->Spline, RoadHeightOffset);
                }
            }
        }
        UE_LOG(LogTemp, Log, TEXT("6/11. POI сгенерированы и их полигоны применены к буферу высот"));
    }
    else
    {
        UE_LOG(LogTemp, Log, TEXT("6/11. Генерация POI отключена"));
    }

    GenerateLayerBuffers();
    UE_LOG(LogTemp, Log, TEXT("7/11. Буферы слоёв заполнены"));

    FlushAllToLandscape();
    UE_LOG(LogTemp, Log, TEXT("8/11. Ландшафт обновлён (высоты и слои)"));

    if (bGenerateRoad)
    {
        BuildRoadVisual();
        UE_LOG(LogTemp, Log, TEXT("9/11. Дорога создана"));
    }

    if (bGeneratePointOfInterest)
    {
        FinalizePOIs();
        UE_LOG(LogTemp, Log, TEXT("10/11. Позиции POI скорректированы по рельефу"));
    }
    
    FlushAllToLandscape();
    
    if (bGeneratePatrols)
    {
        GeneratePatrolManager();
        UE_LOG(LogTemp, Log, TEXT("11/11. Сгенерирован менеджер патрулей"));
    }
    else
    {
        UE_LOG(LogTemp, Log, TEXT("11/11. Менеджер патрулей не генерируется"));
    }

    UE_LOG(LogTemp, Log, TEXT("Генерация полностью завершена"));
#endif
}

//////////////////////////////////////////////////////// Общие методы для буфера высот
void ACityGenerator::InitHeightBuffer()
{
#if WITH_EDITOR
    ULandscapeInfo* info = TargetLandscape->GetLandscapeInfo();
    info->GetLandscapeExtent(CachedMinX, CachedMinY, CachedMaxX, CachedMaxY);
    CachedSizeX = CachedMaxX - CachedMinX + 1;
    CachedSizeY = CachedMaxY - CachedMinY + 1;
    CachedHeightData.SetNum(CachedSizeX * CachedSizeY);
    bHeightBufferDirty = false;
#endif
}

void ACityGenerator::GenerateBaseHeights()
{
#if WITH_EDITOR
    if (!TargetLandscape) return;
    const uint16 midValue = LandscapeDataAccess::MidValue;
    float landscapeZ = TargetLandscape->GetActorTransform().GetLocation().Z;
    float invSizeX = 1.0f / (CachedSizeX - 1);
    float invSizeY = 1.0f / (CachedSizeY - 1);

    for (int32 y = 0; y < CachedSizeY; y++)
    {
        for (int32 x = 0; x < CachedSizeX; x++)
        {
            float fx = x * invSizeX;
            float fy = y * invSizeY;
            float gridX = fx * Resolution;
            float gridY = fy * Resolution;
            float heightCm = GetHeightAtPoint(gridX, gridY);
            int32 heightVal = midValue + FMath::RoundToInt(heightCm);
            heightVal = FMath::Clamp(heightVal, 0, 65535);
            CachedHeightData[y * CachedSizeX + x] = static_cast<uint16>(heightVal);
        }
    }
    bHeightBufferDirty = true;
#endif
}

void ACityGenerator::ApplySplineToHeightBuffer(USplineComponent* Spline, float HeightOffset)
{
#if WITH_EDITOR
    if (!Spline || !TargetLandscape) return;
    Spline->UpdateSpline();
    Spline->UpdateBounds();

    FTransform landscapeTransform = TargetLandscape->GetActorTransform();
    float landscapeZ = landscapeTransform.GetLocation().Z;
    float localStepX = static_cast<float>(CachedMaxX - CachedMinX) / (CachedSizeX - 1);
    float localStepY = static_cast<float>(CachedMaxY - CachedMinY) / (CachedSizeY - 1);
    const uint16 midValue = LandscapeDataAccess::MidValue;

    FBox splineBounds = Spline->Bounds.GetBox().ExpandBy(LandscapeInfluenceRadius);
    FBox localSplineBounds = splineBounds.TransformBy(landscapeTransform.Inverse());

    int startX = FMath::Max(0, FMath::FloorToInt((localSplineBounds.Min.X - CachedMinX) / localStepX));
    int endX = FMath::Min(CachedSizeX - 1, FMath::CeilToInt((localSplineBounds.Max.X - CachedMinX) / localStepX));
    int startY = FMath::Max(0, FMath::FloorToInt((localSplineBounds.Min.Y - CachedMinY) / localStepY));
    int endY = FMath::Min(CachedSizeY - 1, FMath::CeilToInt((localSplineBounds.Max.Y - CachedMinY) / localStepY));

    for (int32 y = startY; y <= endY; y++)
    {
        for (int32 x = startX; x <= endX; x++)
        {
            float localX = CachedMinX + x * localStepX;
            float localY = CachedMinY + y * localStepY;
            FVector worldPos = landscapeTransform.TransformPosition(FVector(localX, localY, 0.0f));
            float currentHeight = landscapeZ + (CachedHeightData[y * CachedSizeX + x] - midValue);

            float inputKey = Spline->FindInputKeyClosestToWorldLocation(worldPos);
            float distanceAlong = Spline->GetDistanceAlongSplineAtSplineInputKey(inputKey);
            FVector splinePoint = Spline->GetLocationAtDistanceAlongSpline(distanceAlong, ESplineCoordinateSpace::World);
            FVector splineUp = Spline->GetUpVectorAtDistanceAlongSpline(distanceAlong, ESplineCoordinateSpace::World);
            float desiredHeight = (splinePoint - splineUp * HeightOffset).Z;
            float horizontalDist = FVector::Dist2D(worldPos, splinePoint);

            if (horizontalDist < LandscapeInfluenceRadius)
            {
                float alpha = 1.0f;
                if (horizontalDist > LandscapeInfluenceRadius - LandscapeFalloff)
                {
                    alpha = 1.0f - (horizontalDist - (LandscapeInfluenceRadius - LandscapeFalloff)) / LandscapeFalloff;
                    alpha = FMath::Clamp(alpha, 0.0f, 1.0f);
                }
                float newHeight = FMath::Lerp(currentHeight, desiredHeight, alpha);
                int32 newHeightVal = midValue + FMath::RoundToInt(newHeight - landscapeZ);
                newHeightVal = FMath::Clamp(newHeightVal, 0, 65535);
                CachedHeightData[y * CachedSizeX + x] = static_cast<uint16>(newHeightVal);
            }
        }
    }
    bHeightBufferDirty = true;
#endif
}

void ACityGenerator::ApplyPolygonToHeightBuffer(USplineComponent* Spline, float HeightOffset)
{
#if WITH_EDITOR
    if (!Spline || !TargetLandscape) return;

    Spline->UpdateSpline();
    Spline->UpdateBounds();

    TArray<FVector2D> polygon;
    int32 numPoints = Spline->GetNumberOfSplinePoints();
    FTransform landscapeTransform = TargetLandscape->GetActorTransform();

    for (int32 i = 0; i < numPoints; i++)
    {
        FVector worldPoint = Spline->GetLocationAtSplinePoint(i, ESplineCoordinateSpace::World);
        FVector localPoint = landscapeTransform.InverseTransformPosition(worldPoint);
        polygon.Add(FVector2D(localPoint.X, localPoint.Y));
    }

    float landscapeZ = landscapeTransform.GetLocation().Z;
    const uint16 midValue = LandscapeDataAccess::MidValue;

    for (int32 y = 0; y < CachedSizeY; y++)
    {
        for (int32 x = 0; x < CachedSizeX; x++)
        {
            float localX = CachedMinX + x * static_cast<float>(CachedMaxX - CachedMinX) / (CachedSizeX - 1);
            float localY = CachedMinY + y * static_cast<float>(CachedMaxY - CachedMinY) / (CachedSizeY - 1);
            FVector2D localPoint(localX, localY);

            if (!IsPointInPolygon(localPoint, polygon))
                continue;

            FVector worldPos = landscapeTransform.TransformPosition(FVector(localX, localY, 0.0f));
            float inputKey = Spline->FindInputKeyClosestToWorldLocation(worldPos);
            FVector splinePoint = Spline->GetLocationAtSplineInputKey(inputKey, ESplineCoordinateSpace::World);
            float desiredHeight = splinePoint.Z + HeightOffset;

            int32 newHeightVal = midValue + FMath::RoundToInt(desiredHeight - landscapeZ);
            newHeightVal = FMath::Clamp(newHeightVal, 0, 65535);
            CachedHeightData[y * CachedSizeX + x] = static_cast<uint16>(newHeightVal);
        }
    }
    bHeightBufferDirty = true;
#endif
}

////////////////////////////////////////////////// Буферы слоев 
void ACityGenerator::GenerateLayerBuffers()
{
#if WITH_EDITOR
    if (!TargetLandscape) return;
    ULandscapeInfo* info = TargetLandscape->GetLandscapeInfo();

    const TArray<EZONE> allZones = {
        EZONE::ChaosCenter, EZONE::ChaosZone, EZONE::ChaosWasteland,
        EZONE::DeepForest, EZONE::Forest, EZONE::Meadow,
        EZONE::Village, EZONE::Farmland, EZONE::Wasteland
    };

    TMap<EZONE, ULandscapeLayerInfoObject*> zoneToLayer;
    for (EZONE zone : allZones)
    {
        FString zoneString = UEnum::GetValueAsString(zone);
        int32 prefixIdx = zoneString.Find(TEXT("::"));
        if (prefixIdx != INDEX_NONE)
            zoneString = zoneString.Mid(prefixIdx + 2);
        ULandscapeLayerInfoObject* layerInfo = info->GetLayerInfoByName(FName(*zoneString));
        if (layerInfo)
            zoneToLayer.Add(zone, layerInfo);
    }

    CachedLayerData.Empty();
    for (auto& pair : zoneToLayer)
    {
        if (pair.Value)
        {
            TArray<uint8> data;
            data.SetNum(CachedSizeX * CachedSizeY);
            CachedLayerData.Add(pair.Value, MoveTemp(data));
        }
    }

    float invSizeX = 1.0f / (CachedSizeX - 1);
    float invSizeY = 1.0f / (CachedSizeY - 1);

    for (int32 y = 0; y < CachedSizeY; y++)
    {
        for (int32 x = 0; x < CachedSizeX; x++)
        {
            float fx = x * invSizeX;
            float fy = y * invSizeY;
            float gridX = fx * Resolution;
            float gridY = fy * Resolution;

            int x0 = FMath::FloorToInt(gridX);
            int x1 = FMath::Min(x0 + 1, Resolution - 1);
            int y0 = FMath::FloorToInt(gridY);
            int y1 = FMath::Min(y0 + 1, Resolution - 1);

            float fracX = gridX - x0;
            float fracY = gridY - y0;

            EZONE zone00 = ZoneGen->GetZoneByIndex(x0, y0);
            EZONE zone10 = ZoneGen->GetZoneByIndex(x1, y0);
            EZONE zone01 = ZoneGen->GetZoneByIndex(x0, y1);
            EZONE zone11 = ZoneGen->GetZoneByIndex(x1, y1);

            const FZoneLayerWeights& w00 = ZoneWeights.FindRef(zone00);
            const FZoneLayerWeights& w10 = ZoneWeights.FindRef(zone10);
            const FZoneLayerWeights& w01 = ZoneWeights.FindRef(zone01);
            const FZoneLayerWeights& w11 = ZoneWeights.FindRef(zone11);

            for (auto& layerPair : CachedLayerData)
            {
                ULandscapeLayerInfoObject* Layer = layerPair.Key;
                EZONE zoneForLayer = *zoneToLayer.FindKey(Layer);
                uint8 v00 = 0, v10 = 0, v01 = 0, v11 = 0;
                switch (zoneForLayer)
                {
                    case EZONE::ChaosCenter:   v00 = w00.ChaosCenter; v10 = w10.ChaosCenter; v01 = w01.ChaosCenter; v11 = w11.ChaosCenter; break;
                    case EZONE::ChaosZone:     v00 = w00.ChaosZone;   v10 = w10.ChaosZone;   v01 = w01.ChaosZone;   v11 = w11.ChaosZone;   break;
                    case EZONE::ChaosWasteland:v00 = w00.ChaosWasteland; v10 = w10.ChaosWasteland; v01 = w01.ChaosWasteland; v11 = w11.ChaosWasteland; break;
                    case EZONE::DeepForest:    v00 = w00.DeepForest;  v10 = w10.DeepForest;  v01 = w01.DeepForest;  v11 = w11.DeepForest;  break;
                    case EZONE::Forest:        v00 = w00.Forest;      v10 = w10.Forest;      v01 = w01.Forest;      v11 = w11.Forest;      break;
                    case EZONE::Meadow:        v00 = w00.Meadow;      v10 = w10.Meadow;      v01 = w01.Meadow;      v11 = w11.Meadow;      break;
                    case EZONE::Village:       v00 = w00.Village;     v10 = w10.Village;     v01 = w01.Village;     v11 = w11.Village;     break;
                    case EZONE::Farmland:      v00 = w00.Farmland;    v10 = w10.Farmland;    v01 = w01.Farmland;    v11 = w11.Farmland;    break;
                    case EZONE::Wasteland:     v00 = w00.Wasteland;   v10 = w10.Wasteland;   v01 = w01.Wasteland;   v11 = w11.Wasteland;   break;
                    default: break;
                }
                float val0 = FMath::Lerp(static_cast<float>(v00), static_cast<float>(v10), fracX);
                float val1 = FMath::Lerp(static_cast<float>(v01), static_cast<float>(v11), fracX);
                uint8 weight = static_cast<uint8>(FMath::RoundToInt(FMath::Lerp(val0, val1, fracY)));
                layerPair.Value[y * CachedSizeX + x] = weight;
            }
        }
    }
    bLayerBufferDirty = true;
#endif
}

//////////////////////////////////////////////////// Применение высот и слоев
void ACityGenerator::FlushAllToLandscape()
{
#if WITH_EDITOR
    if (!bHeightBufferDirty && !bLayerBufferDirty) return;
    if (!TargetLandscape) return;
    
    TargetLandscape->bEnableEditorLayersTick = false;
    TargetLandscape->Modify();

    ULandscapeInfo* info = TargetLandscape->GetLandscapeInfo();
    FLandscapeEditDataInterface landscapeEdit(info);

    if (bHeightBufferDirty)
    {
        landscapeEdit.SetHeightData(CachedMinX, CachedMinY, CachedMaxX, CachedMaxY,
                                    CachedHeightData.GetData(), CachedSizeX, true);
        bHeightBufferDirty = false;
    }

    if (bLayerBufferDirty)
    {
        for (auto& pair : CachedLayerData)
        {
            landscapeEdit.SetAlphaData(pair.Key, CachedMinX, CachedMinY, CachedMaxX, CachedMaxY,
                                       pair.Value.GetData(), CachedSizeX, ELandscapeLayerPaintingRestriction::None);
        }
        bLayerBufferDirty = false;
    }

    landscapeEdit.Flush();

    for (auto& pair : info->XYtoComponentMap)
    {
        if (ULandscapeComponent* comp = pair.Value)
        {
            comp->UpdateMaterialInstances();
            comp->MarkRenderStateDirty();
        }
    }
    TargetLandscape->PostEditChange();
    TargetLandscape->RecreateCollisionComponents();
    TargetLandscape->MarkPackageDirty();
#endif
}

/////////////////////////////////////////////////////////// Методы для создания дороги
void ACityGenerator::PrepareRoadSpline()
{
#if WITH_EDITOR
    if (!TargetLandscape) return;
    ClearRoad();
    TArray<FVector> path = ZoneGen->FindRandomBorderPath();

    RoadIndices.Empty();
    for (int i = 0; i < path.Num(); i += RoadPointStep)
    {
        int gridX = FMath::RoundToInt(path[i].X);
        int gridY = FMath::RoundToInt(path[i].Y);
        RoadIndices.Add({gridX, gridY});
    }

    ULandscapeInfo* info = TargetLandscape->GetLandscapeInfo();
    int32 minX, minY, maxX, maxY;
    info->GetLandscapeExtent(minX, minY, maxX, maxY);
    FTransform landscapeTransform = TargetLandscape->GetActorTransform();
    float landscapeZ = landscapeTransform.GetLocation().Z;

    TArray<FVector> splinePoints;
    for (int i = 0; i < path.Num(); i += RoadPointStep)
    {
        int gridX = FMath::RoundToInt(path[i].X);
        int gridY = FMath::RoundToInt(path[i].Y);
        float localX = FMath::Lerp(static_cast<float>(minX), static_cast<float>(maxX), static_cast<float>(gridX) / (Resolution - 1));
        float localY = FMath::Lerp(static_cast<float>(minY), static_cast<float>(maxY), static_cast<float>(gridY) / (Resolution - 1));
        FVector worldPos = landscapeTransform.TransformPosition(FVector(localX, localY, 0.0f));
        splinePoints.Add(FVector(worldPos.X, worldPos.Y, landscapeZ));
    }

    LastRoadPoints = splinePoints;
    CreateTempRoadSpline(splinePoints);
    if (CurrentRoadSpline)
        CurrentRoadSpline->UpdateBounds();
#endif
}

void ACityGenerator::BuildRoadVisual()
{
#if WITH_EDITOR
    if (!CurrentRoadSpline || !TargetLandscape) return;
    TArray<FVector> finalPoints;
    int32 numPoints = CurrentRoadSpline->GetNumberOfSplinePoints();
    for (int32 i = 0; i < numPoints; i++)
    {
        FVector point = CurrentRoadSpline->GetLocationAtSplinePoint(i, ESplineCoordinateSpace::World);
        float landscapeHeight = TargetLandscape->GetHeightAtLocation(point).Get(0.0f);
        finalPoints.Add(FVector(point.X, point.Y, landscapeHeight + RoadSplineOffset));
    }

    if (CurrentRoadActor)
    {
        CurrentRoadActor->Destroy();
        CurrentRoadActor = nullptr;
        CurrentRoadSpline = nullptr;
    }
    CreateFinalRoadSpline(finalPoints);
#endif
}

USplineComponent* ACityGenerator::CreateTempRoadSpline(const TArray<FVector>& Points)
{
#if WITH_EDITOR
    UWorld* world = GetWorld();
    if (!world) return nullptr;
    FActorSpawnParameters spawnParams;
    spawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    
    AActor* splineActor = world->SpawnActor<AActor>(AActor::StaticClass(), Points[0], FRotator::ZeroRotator, spawnParams);
    USplineComponent* splineComp = NewObject<USplineComponent>(splineActor, USplineComponent::StaticClass());
    
    splineComp->SetMobility(EComponentMobility::Movable);
    splineComp->RegisterComponent();
    splineActor->AddInstanceComponent(splineComp);
    splineActor->SetRootComponent(splineComp);
    splineComp->ClearSplinePoints();
    
    for (const FVector& pt : Points)
    {
        splineComp->AddSplinePoint(pt, ESplineCoordinateSpace::World);
    }
    splineComp->UpdateSpline();
    
    for (int i = 0; i < splineComp->GetNumberOfSplinePoints(); i++)
    {
        splineComp->SetSplinePointType(i, ESplinePointType::Curve);
    }

    CurrentRoadActor = splineActor;
    CurrentRoadSpline = splineComp;
    return splineComp;
#else
    return nullptr;
#endif
}

USplineComponent* ACityGenerator::CreateFinalRoadSpline(const TArray<FVector>& Points)
{
#if WITH_EDITOR
    UWorld* world = GetWorld();
    if (!world) return nullptr;
    FActorSpawnParameters spawnParams;
    spawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    
    AActor* splineActor = world->SpawnActor<AActor>(AActor::StaticClass(), Points[0], FRotator::ZeroRotator, spawnParams);
    USplineComponent* splineComp = NewObject<USplineComponent>(splineActor, USplineComponent::StaticClass());
    
    splineComp->SetMobility(EComponentMobility::Movable);
    splineComp->RegisterComponent();
    splineActor->AddInstanceComponent(splineComp);
    splineActor->SetRootComponent(splineComp);
    splineComp->ClearSplinePoints();
    
    for (const FVector& pt : Points)
    {
        splineComp->AddSplinePoint(pt, ESplineCoordinateSpace::World);
    }
    splineComp->UpdateSpline();
    
    for (int i = 0; i < splineComp->GetNumberOfSplinePoints(); i++)
    {
        splineComp->SetSplinePointType(i, ESplinePointType::Curve);
    }

    if (bUseRoadMesh && RoadMeshAsset)
    {
        float scaleX = 1.0f, scaleY = 1.0f;
        if (RoadMeshOriginalWidth > 0.0f && RoadMeshWidth > 0.0f)
        {
            scaleY = RoadMeshWidth / RoadMeshOriginalWidth;
            scaleX = RoadMeshHeight / RoadMeshOriginalHeight;
        }
        int32 numSegments = splineComp->GetNumberOfSplinePoints() - 1;
        for (int32 i = 0; i < numSegments; i++)
        {
            FVector startPos = splineComp->GetLocationAtSplinePoint(i, ESplineCoordinateSpace::World);
            FVector endPos   = splineComp->GetLocationAtSplinePoint(i + 1, ESplineCoordinateSpace::World);
            FVector startTan = splineComp->GetTangentAtSplinePoint(i, ESplineCoordinateSpace::World);
            FVector endTan   = splineComp->GetTangentAtSplinePoint(i + 1, ESplineCoordinateSpace::World);
            
            USplineMeshComponent* meshComp = NewObject<USplineMeshComponent>(splineActor, USplineMeshComponent::StaticClass());
            
            meshComp->SetMobility(EComponentMobility::Movable);
            meshComp->RegisterComponent();
            
            splineActor->AddInstanceComponent(meshComp);
            meshComp->AttachToComponent(splineComp, FAttachmentTransformRules::KeepRelativeTransform);
            meshComp->SetStaticMesh(RoadMeshAsset);
            
            meshComp->SetForwardAxis(ESplineMeshAxis::Y);
            meshComp->SetStartRoll(RoadRollRotation);
            meshComp->SetEndRoll(RoadRollRotation);
            meshComp->SetStartScale(FVector2D(scaleX, scaleY));
            meshComp->SetEndScale(FVector2D(scaleX, scaleY));
            
            meshComp->SetStartAndEnd(startPos, startTan, endPos, endTan, true);
            
            meshComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
            meshComp->SetCullDistance(0.0f);
            meshComp->SetCastShadow(true);
            
            meshComp->bCastDynamicShadow = true;
            meshComp->bCastStaticShadow = true;
            CreatedRoadMeshes.Add(meshComp);
        }
    }
    CurrentRoadActor = splineActor;
    CurrentRoadSpline = splineComp;
    return splineComp;
#else
    return nullptr;
#endif
}

void ACityGenerator::ClearRoad()
{
#if WITH_EDITOR
    if (CurrentRoadActor && IsValid(CurrentRoadActor))
    {
        CreatedRoadMeshes.Empty();
        CurrentRoadActor->Destroy();
        CurrentRoadActor = nullptr;
        CurrentRoadSpline = nullptr;
    }
#endif
}

void ACityGenerator::GenerateRoad()
{
#if WITH_EDITOR
    UE_LOG(LogTemp, Log, TEXT("Ручная генерация дороги (без изменения ландшафта)"));
    PrepareRoadSpline();
    BuildRoadVisual();
#endif
}

/////////////////////////////////////////////////////////// Точки интереса
void ACityGenerator::FinalizePOIs()
{
#if WITH_EDITOR
    if (!TargetLandscape) return;
    for (APointOfInterest* poi : POIs)
    {
        if (poi)
        {
            FVector worldPos = GetWorldCoordinates(poi->Indices.first, poi->Indices.second);
            float height = TargetLandscape->GetHeightAtLocation(worldPos).Get(0.0f);
            poi->SetActorLocation(FVector(worldPos.X, worldPos.Y, height));
        }
    }
#endif
}

////////////////////////////////////////////////// Вспомогательные методы
bool ACityGenerator::IsPointInPolygon(const FVector2D& Point, const TArray<FVector2D>& Polygon)
{
    bool inside = false;
    int32 n = Polygon.Num();
    for (int32 i = 0, j = n - 1; i < n; j = i++)
    {
        const FVector2D& vi = Polygon[i];
        const FVector2D& vj = Polygon[j];
        bool isInside = ((vi.Y > Point.Y) != (vj.Y > Point.Y)) &&
                         (Point.X < (vj.X - vi.X) * (Point.Y - vi.Y) / (vj.Y - vi.Y) + vi.X);
        if (isInside) inside = !inside;
    }
    return inside;
}

FVector ACityGenerator::GetWorldCoordinates(int GridX, int GridY) const
{
#if WITH_EDITOR
    if (!TargetLandscape) return FVector::ZeroVector;
    ULandscapeInfo* info = TargetLandscape->GetLandscapeInfo();
    int32 minX, minY, maxX, maxY;
    info->GetLandscapeExtent(minX, minY, maxX, maxY);
    
    float tX = static_cast<float>(GridX) / (Resolution - 1);
    float tY = static_cast<float>(GridY) / (Resolution - 1);
    float localX = FMath::Lerp(static_cast<float>(minX), static_cast<float>(maxX), tX);
    float localY = FMath::Lerp(static_cast<float>(minY), static_cast<float>(maxY), tY);
    
    FVector localPos(localX, localY, 0.0f);
    
    return TargetLandscape->GetActorTransform().TransformPosition(localPos);
#else
    return FVector::ZeroVector;
#endif
}

float ACityGenerator::GetRawNoise(int GridX, int GridY) const
{
    float worldX = static_cast<float>(GridX) / ReliefResolution;
    float worldY = static_cast<float>(GridY) / ReliefResolution;
    float nx = worldX * TerrainFrequency;
    float ny = worldY * TerrainFrequency;
    float value = 0.0f;
    float amplitude = 1.0f;
    float frequency = 1.0f;
    
    for (int octave = 0; octave < TerrainOctaves; octave++)
    {
        float perlin = FMath::PerlinNoise2D(FVector2D(nx * frequency, ny * frequency));
        value += perlin * amplitude;
        amplitude *= TerrainPersistence;
        frequency *= 2.0f;
    }
    
    return value;
}

void ACityGenerator::ComputeSmoothedAmplitude()
{
    int res = Resolution;
    SmoothedAmplitude.assign(res, std::vector<float>(res, 1.0f));
    for (int x = 0; x < res; x++)
    {
        for (int y = 0; y < res; y++)
        {
            if (float* pA = ZoneAmplitudeScale.Find(ZoneGen->GetZoneByIndex(x, y)))
                SmoothedAmplitude[y][x] = *pA;
        }
    }

    int radius = AmplitudeBlurRadius;
    int size = 2 * radius + 1;
    std::vector<std::vector<float>> kernel(size, std::vector<float>(size));
    float sigma = radius / 2.0f;
    float sum = 0.0f;
    for (int dx = -radius; dx <= radius; dx++)
    {
        for (int dy = -radius; dy <= radius; dy++)
        {
            float weight = exp(-(dx*dx + dy*dy) / (2.0f * sigma * sigma));
            kernel[dy + radius][dx + radius] = weight;
            sum += weight;
        }
    }
    for (auto& row : kernel)
    {
        for (float& w : row)
        {
            w /= sum;
        }
    }

    std::vector<std::vector<float>> temp = SmoothedAmplitude;
    for (int x = radius; x < res - radius; x++)
    {
        for (int y = radius; y < res - radius; y++)
        {
            float val = 0.0f;
            for (int dx = -radius; dx <= radius; dx++)
            {
                for (int dy = -radius; dy <= radius; dy++)
                {
                    val += kernel[dy + radius][dx + radius] * temp[y + dy][x + dx];
                }
            }
            SmoothedAmplitude[y][x] = val;
        }
    }
}

float ACityGenerator::GetHeightAtPoint(float fx, float fy) const
{
    int x0 = FMath::Clamp(FMath::FloorToInt(fx), 0, Resolution - 1);
    int x1 = FMath::Min(x0 + 1, Resolution - 1);
    int y0 = FMath::Clamp(FMath::FloorToInt(fy), 0, Resolution - 1);
    int y1 = FMath::Min(y0 + 1, Resolution - 1);
    float fracX = fx - x0;
    float fracY = fy - y0;

    float a00 = SmoothedAmplitude[y0][x0];
    float a10 = SmoothedAmplitude[y0][x1];
    float a01 = SmoothedAmplitude[y1][x0];
    float a11 = SmoothedAmplitude[y1][x1];
    float a0 = FMath::Lerp(a00, a10, fracX);
    float a1 = FMath::Lerp(a01, a11, fracX);
    float localScale = FMath::Lerp(a0, a1, fracY);

    float h00 = GetRawNoise(x0, y0);
    float h10 = GetRawNoise(x1, y0);
    float h01 = GetRawNoise(x0, y1);
    float h11 = GetRawNoise(x1, y1);
    float h0 = FMath::Lerp(h00, h10, fracX);
    float h1 = FMath::Lerp(h01, h11, fracX);
    float rawHeight = FMath::Lerp(h0, h1, fracY);

    return rawHeight * TerrainAmplitude * localScale;
}

void ACityGenerator::GeneratePatrolManager()
{
    if (!PatrolManagerClass)
    {
        return;
    }
    
    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    
    APatrolmanager* PM = GetWorld()->SpawnActor<APatrolmanager>(PatrolManagerClass, SpawnParams);
    
    PM->Initialize(POIs, TargetLandscape->GetComponentsBoundingBox(), PatrolPointClass, AvailableEnemies);
}