// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: idle = max(0, 1 - (1/framePeriod) * (t1d8 + t1d0 + t1c8), 0) * 100 (the dutyCycle() sum, name provisional).
#include "util/RunStateOwner.h"
#include "util/Math.h"

namespace RBX
{
	double RunService::getIdleCpuPercent() const
	{
		double idle = 1.0 - (1.0 / framePeriod) * (unknown0x1d8 + unknown0x1d0 + unknown0x1c8);
		return std::max(0.0, idle) * 100.0;
	}
}
