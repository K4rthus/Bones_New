// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Noise/ZoneGenerator.h"
#include "Structures/EZones.h"
#include "Landscape.h"
#include "Patrolmanager.h"
#include "Components/SplineMeshComponent.h"
#include "PoI/PoiGenerator.h"
#include "PoI/PointOfInterest.h"
#include "PoI/ZoneParams.h"
#include "CityGenerator.generated.h"

struct FPoiSpawnParams;

USTRUCT(BlueprintType)
struct FZoneLayerWeights
{
  GENERATED_BODY()

  UPROPERTY(EditAnywhere, Category = "LayerWeights")
  uint8 ChaosCenter = 0;

  UPROPERTY(EditAnywhere, Category = "LayerWeights")
  uint8 ChaosZone = 0;

  UPROPERTY(EditAnywhere, Category = "LayerWeights")
  uint8 ChaosWasteland = 0;

  UPROPERTY(EditAnywhere, Category = "LayerWeights")
  uint8 DeepForest = 0;

  UPROPERTY(EditAnywhere, Category = "LayerWeights")
  uint8 Forest = 0;

  UPROPERTY(EditAnywhere, Category = "LayerWeights")
  uint8 Meadow = 0;

  UPROPERTY(EditAnywhere, Category = "LayerWeights")
  uint8 Village = 0;

  UPROPERTY(EditAnywhere, Category = "LayerWeights")
  uint8 Farmland = 0;

  UPROPERTY(EditAnywhere, Category = "LayerWeights")
  uint8 Wasteland = 0;
};

UCLASS()
class BONES_API ACityGenerator : public AActor
{
  GENERATED_BODY()

public:
  ACityGenerator();

protected:
  virtual void BeginPlay() override;
  virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

public:
  // Разрешение сетки для зон
  UPROPERTY(EditAnywhere, Category = "Generation")
  int Resolution = 1000;
  // Разрешение сетки для рельефа
  UPROPERTY(EditAnywhere, Category = "Generation")
  int ReliefResolution = 1000;
  // Случайное число
  UPROPERTY(EditAnywhere, Category = "Generation")
  int Seed = 1337;

  // Генерация в редакторе
  UFUNCTION(CallInEditor, Category = "Generation")
  void Generate();


  // Параметры рельефа

  UPROPERTY(EditAnywhere, Category = "Terrain")
  float TerrainAmplitude = 500.0f;

  UPROPERTY(EditAnywhere, Category = "Terrain")
  float TerrainFrequency = 0.002f;

  UPROPERTY(EditAnywhere, Category = "Terrain")
  int TerrainOctaves = 4;

  UPROPERTY(EditAnywhere, Category = "Terrain")
  float TerrainPersistence = 0.5f;

  UPROPERTY(EditAnywhere, Category = "Terrain", meta = (ClampMin = "1", ClampMax = "100"))
  int AmplitudeBlurRadius = 3;


  // Ссылка на ландшафт
  UPROPERTY(EditAnywhere, Category = "Landscape")
  ALandscape* TargetLandscape;

  // Ссылка на материал ландшафта
  UPROPERTY(EditAnywhere, Category = "Materials")
  UMaterialInterface* LandscapeMaterial;

  // Веса для текстурирования зон
  UPROPERTY(EditAnywhere, Category = "Zone Weights")
  TMap<EZONE, FZoneLayerWeights> ZoneWeights;

  // Масштабирование рельефа по зонам
  UPROPERTY(EditAnywhere, Category = "Zone Amplitude")
  TMap<EZONE, float> ZoneAmplitudeScale;

  // Сгенерировать дорогу
  UFUNCTION(CallInEditor, Category = "Road")
  void GenerateRoad();

  // Флаг генерации дороги
  UPROPERTY(EditAnywhere, Category = "Road")
  bool bGenerateRoad = false;

  // Шаг точек дороги
  UPROPERTY(EditAnywhere, Category = "Road")
  int RoadPointStep = 20;

  // Использовать меш для дороги
  UPROPERTY(EditAnywhere, Category = "Road")
  bool bUseRoadMesh = false;

  // Меш дороги
  UPROPERTY(EditAnywhere, Category = "Road")
  UStaticMesh* RoadMeshAsset = nullptr;

  // Требуемая ширина дороги
  UPROPERTY(EditAnywhere, Category = "Road")
  float RoadMeshWidth = 500.0f;

  // Оригинальная ширина дороги
  UPROPERTY(EditAnywhere, Category = "Road")
  float RoadMeshOriginalWidth = 500.0f;

  // Требуемая высота дороги
  UPROPERTY(EditAnywhere, Category = "Road")
  float RoadMeshHeight = 20.0f;

  // Оригинальная высота дороги
  UPROPERTY(EditAnywhere, Category = "Road")
  float RoadMeshOriginalHeight = 500.0f;

  // Roll-поворот дороги
  UPROPERTY(EditAnywhere, Category = "Road")
  float RoadRollRotation = 1.56f;

  // Флаг выравнивания ландшафта под дорогу
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road")
  bool bAlignLandscapeToRoad = false;

  // Радиус влияния дороги на ландшафт
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road")
  float LandscapeInfluenceRadius = 800.0f;

  // Расстояние сглаживания влияния дороги
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road")
  float LandscapeFalloff = 400.0f;

  // Смещение рельефа на дороге(в мировых координатах)
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road")
  float RoadHeightOffset = 10.0f;

  // Смещение сплайна дороги над рельефом
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road")
  float RoadSplineOffset = 10.0f;

  // Точки интереса
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PoI")
  bool bGeneratePointOfInterest = false;
  // Число точек интереса
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PoI")
  int PoiNumber = 5;
  // Список доступных POI с параметрами
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PoI")
  TArray<FPoiSpawnParams> AllowedPoints;



  // Ссылка на менеджер патрулей
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemies")
  bool bGeneratePatrols;
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemies")
  TSubclassOf<APatrolmanager> PatrolManagerClass;
  UPROPERTY(EditAnywhere, Category = "Enemies")
  TSubclassOf<APatrolPoint> PatrolPointClass;
  UPROPERTY(EditAnywhere, Category = "Enemies")
  TArray<TSubclassOf<AEnemyCharacter>> AvailableEnemies;

private:
  // Генераторы
  std::unique_ptr<ZoneGenerator> ZoneGen;
  std::unique_ptr<PoiGenerator> PoiGen;

  // Вспомогательные данные
  float CellSize;
  std::vector<std::vector<float>> SmoothedAmplitude;

  // Буферы для ландшафта
  TArray<uint16> CachedHeightData;
  TMap<ULandscapeLayerInfoObject*, TArray<uint8>> CachedLayerData;
  int32 CachedMinX, CachedMinY, CachedMaxX, CachedMaxY;
  int32 CachedSizeX, CachedSizeY;
  bool bHeightBufferDirty;
  bool bLayerBufferDirty;

  // Дорога
  AActor* CurrentRoadActor = nullptr;
  USplineComponent* CurrentRoadSpline = nullptr;
  TArray<USplineMeshComponent*> CreatedRoadMeshes;
  TArray<FVector> LastRoadPoints;
  TArray<std::pair<int, int>> RoadIndices;

  // POI
  TArray<ZoneParams> Params;
  TArray<APointOfInterest*> POIs;

  // Вспомогательные методы
  float GetRawNoise(int GridX, int GridY) const;
  float GetHeightAtPoint(float fx, float fy) const;
  void ComputeSmoothedAmplitude();
  FVector GetWorldCoordinates(int GridX, int GridY) const;

  // Методы для буферизации высот и зон
  void InitHeightBuffer();
  void GenerateBaseHeights();
  void ApplySplineToHeightBuffer(USplineComponent* Spline, float HeightOffset);
  void ApplyPolygonToHeightBuffer(USplineComponent* Spline, float HeightOffset);
  void GenerateLayerBuffers();
  void FlushAllToLandscape();

  // Методы для работы с дорогой
  void PrepareRoadSpline();
  void BuildRoadVisual();
  USplineComponent* CreateTempRoadSpline(const TArray<FVector>& Points);
  USplineComponent* CreateFinalRoadSpline(const TArray<FVector>& Points);
  void ClearRoad();

  // Методы для POI
  void FinalizePOIs();

  // Методы для патрулей
  void GeneratePatrolManager();

  // Вспомогательная геометрия
  static bool IsPointInPolygon(const FVector2D& Point, const TArray<FVector2D>& Polygon);
};