// PointOfInterest.cpp
#include "PointOfInterest.h"

APointOfInterest::APointOfInterest()
{
	PrimaryActorTick.bCanEverTick = true;

	// Создаём корневой компонент - сплайн
	Spline = CreateDefaultSubobject<USplineComponent>(TEXT("Spline"));
	RootComponent = Spline;
}

void APointOfInterest::BeginPlay()
{
	Super::BeginPlay();
}

void APointOfInterest::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}