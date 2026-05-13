// PointOfInterest.h
#pragma once

#include "CoreMinimal.h"
#include "Components/SplineComponent.h"
#include "GameFramework/Actor.h"
#include "PointOfInterest.generated.h"

UCLASS()
class BONES_API APointOfInterest : public AActor
{
	GENERATED_BODY()

public:
	APointOfInterest();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	// Компонент сплайна для возможных дополнительных путей (например, тропинки от POI к дороге)
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Spline")
	USplineComponent* Spline;

	std::pair<int, int> Indices;
};