// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/Vector3int32.h"
#include "v8world/SpatialHash2008.h"
#include <math.h>

struct SystemAddress
{
	unsigned int binaryAddress;
	unsigned short port;
};

extern const SystemAddress UNASSIGNED_SYSTEM_ADDRESS;
const SystemAddress UNASSIGNED_SYSTEM_ADDRESS = {0xFFFFFFFF, 0xFFFF};

namespace RBX
{
	// INFERRED: scalar analog of sub_00659460's per-axis math; the caller (ExSpatialHash::computeMinMax) has no recovered source.
	int exToGrid(float value, int level)
	{
		double scale = 1.0 / (double)(SpatialHash::gridSize << level);
		return (int)floor((float)(value * scale));
	}
}
