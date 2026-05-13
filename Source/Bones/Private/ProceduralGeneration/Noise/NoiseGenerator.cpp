// Fill out your copyright notice in the Description page of Project Settings.

#include "NoiseGenerator.h"
#include <random>
#include <cmath>

NoiseGenerator::NoiseGenerator(int seed)
    : Seed(seed)
{
    std::mt19937 rng(seed);
    RNG = rng;
}

FVector2D NoiseGenerator::GetGradient(int ix, int iy) const
{
    uint64 key = (static_cast<uint64>(ix) << 32) | static_cast<uint64>(iy);
    
    auto it = GradientCache.find(key);
    if (it != GradientCache.end())
    {
        return it->second;
    }
    
    std::mt19937 localRNG(ix * 3446321 ^ iy * 647563686 + Seed);
    std::uniform_real_distribution<double> dist(0.0, 2.0 * PI);
    double angle = dist(localRNG);
    
    FVector2D gradient(FMath::Cos(angle), FMath::Sin(angle));
    GradientCache[key] = gradient;
    
    return gradient;
}

double NoiseGenerator::DotGridGradient(int ix, int iy, double x, double y) const
{
    FVector2D gradient = GetGradient(ix, iy);
    double dx = x - ix;
    double dy = y - iy;
    return dx * gradient.X + dy * gradient.Y;
}

double NoiseGenerator::Smooth(double t) const
{
    return t * t * t * (t * (t * 6 - 15) + 10);
}

double NoiseGenerator::Lerp(double a, double b, double t) const
{
    return a + t * (b - a);
}

double NoiseGenerator::Noise(double x, double y) const
{
    int x0 = static_cast<int>(floor(x));
    int x1 = x0 + 1;
    int y0 = static_cast<int>(floor(y));
    int y1 = y0 + 1;
    
    double sx = Smooth(x - x0);
    double sy = Smooth(y - y0);
    
    double n0 = DotGridGradient(x0, y0, x, y);
    double n1 = DotGridGradient(x1, y0, x, y);
    double ix0 = Lerp(n0, n1, sx);
    
    n0 = DotGridGradient(x0, y1, x, y);
    n1 = DotGridGradient(x1, y1, x, y);
    double ix1 = Lerp(n0, n1, sx);
    
    return Lerp(ix0, ix1, sy);
}

double NoiseGenerator::PerlinNoise(double x, double y, int octaves, double persistence)
{
    double result = 0.0;
    double amplitude = 1.0;
    double frequency = 1.0;
    double maxValue = 0.0;
    
    for (int i = 0; i < octaves; i++)
    {
        result += Noise(x * frequency, y * frequency) * amplitude;
        maxValue += amplitude;
        
        amplitude *= persistence;
        frequency *= 2.0;
    }
    
    if (maxValue > 0.0)
    {
        result /= maxValue;
    }
    
    return result;
}