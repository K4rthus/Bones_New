// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include <random>
#include <unordered_map>
#include <vector>

class BONES_API NoiseGenerator
{
public:
	NoiseGenerator(int seed = 42);
    
	double PerlinNoise(double x, double y, int octaves = 4, double persistence = 0.5);
    
private:
	int Seed;
	std::mt19937 RNG;
    
	mutable std::unordered_map<uint64, FVector2D> GradientCache;
    
	FVector2D GetGradient(int ix, int iy) const;
    
	double DotGridGradient(int ix, int iy, double x, double y) const;
    
	double Smooth(double t) const;
    
	double Lerp(double a, double b, double t) const;
    
	double Noise(double x, double y) const;
};