// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PatrolPoint.generated.h"

UCLASS()
class BONES_API APatrolPoint : public AActor
{
	GENERATED_BODY()

public:
	APatrolPoint(FVector Position): Position(Position) {};
	APatrolPoint();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;
	
	FVector GetPosition() const {return Position;};
	
private:
	FVector Position;
};
