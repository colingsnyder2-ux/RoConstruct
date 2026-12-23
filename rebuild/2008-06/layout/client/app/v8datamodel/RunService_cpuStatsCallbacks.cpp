// =============================================================================
// RunService_cpuStatsCallbacks.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/RunService_cpuStatsCallbacks.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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
