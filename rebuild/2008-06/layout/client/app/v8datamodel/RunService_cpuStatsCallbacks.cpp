// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/RunStateOwner.h"

namespace RBX
{
	// INFERRED: 005a0090 is the "Physics CPU %" callback; field +0x1c8 from the stats contract above.
	double RunService::getPhysicsCpuPercent() const
	{
		return (1.0 / framePeriod) * unknown0x1c8 * 100.0;
	}

	// INFERRED: 005a00b0 is the "Render CPU %" callback; field +0x1d0 from the stats contract above.
	double RunService::getRenderCpuPercent() const
	{
		return (1.0 / framePeriod) * unknown0x1d0 * 100.0;
	}

	// INFERRED: 005a00d0 is the "Ui CPU %" callback; field +0x1d8 from the stats contract above.
	double RunService::getUiCpuPercent() const
	{
		return (1.0 / framePeriod) * unknown0x1d8 * 100.0;
	}
}
