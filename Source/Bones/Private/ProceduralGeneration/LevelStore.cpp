// Fill out your copyright notice in the Description page of Project Settings.


#include "LevelStore.h"


// Sets default values
ALevelStore::ALevelStore()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void ALevelStore::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ALevelStore::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

