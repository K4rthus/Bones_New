// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LevelStore.generated.h"

UCLASS()
class BONES_API ALevelStore : public AActor
{
	GENERATED_BODY()

public:
	ALevelStore();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Levels1")
	TArray<TSoftObjectPtr<UWorld>> Levels;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
