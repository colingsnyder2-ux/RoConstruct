// native-flags: /I{headers}/_scratch_reg /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 2008-06 native RBX::RunService::getIdleCpuPercent 00575690 (72 B). Declaration from the scratch RunStateOwner.h copy.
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
