// native-flags: /O2 /GS- /MD /fp:fast
// 2008-06 native RBX::RunService CPU-percent getters (draft, lane ownerless:005a00b0).
// Real ownership: RBX::RunService, not the mined "RBX::SpecialShape" stand-in.
//   Evidence:
//   - The real native SpecialShape is 0x18c bytes (native-headers/v8datamodel/SpecialShape.h) and ends at
//     +0x188, so a getter reading [ecx+0x1c0], [ecx+0x1d0], [ecx+0x1d8] cannot be a SpecialShape method.
//   - RBX::RunService (native-headers/util/RunStateOwner.h) has framePeriod at +0x1c0 and the accumulated
//     time doubles unknown0x1c8/+0x1d0/+0x1d8 at exactly those offsets (record_native_run_service.py
//     asserts the offsets 0x1b4,0x1b8,0x1c0,0x1c8,0x1d0,0x1d8,0x1e0,...). dutyCycle() uses the same
//     (1.0 / framePeriod) * time formula.
//   - The WorkspaceStatsItem constructor 005a5c90 binds these callbacks to "Physics CPU %", "Render CPU %"
//     and "Ui CPU %" with a const RunService* (see
//     work/big-mining-2008-20261020/workspace-stats-native-constructor-contract.json).
//   - mined 100% statement-order analog: (1.0 / m_1c0) * m_time * 100.0; compiler 50727, /O2 /GS- /MD /fp:fast.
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
