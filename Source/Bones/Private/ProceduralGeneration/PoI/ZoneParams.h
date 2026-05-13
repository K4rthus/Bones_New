#pragma once
#include "PointOfInterest.h"
#include "ProceduralGeneration/Structures/EZones.h"
#include <set>

struct ZoneParams
{
	EZONE Zone;
	
	bool bHasPoI = false;
	
	float Area;
	
	FVector Center = FVector::ZeroVector;
	
	std::vector<std::pair<int, int>> cells;
};