// =============================================================================
// KernelLeafGetters.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8kernel/KernelLeafGetters.cpp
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

// INFERRED: 005faa30 reads kernelData +0x10 = leafBodies.num (leafBodies +0xc), the 'numLeafBodies' stat; Kernel2008.h's
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include <G3D/Array.h>
#include "v8kernel/Connector2008.h"
#include "v8kernel/Constants.h"
#include "util/Profiling.h"
#include "util/Math.h"
#include "v8kernel/Kernel2008.h"
#include "v8kernel/KernelData2008.h"

namespace RBX
{
	int Kernel::numLeafBodies() const
	{
		return kernelData->leafBodies.size();
	}

	float Kernel::totalKineticEnergy() const
	{
		return connectorSpringEnergy() + bodyKineticEnergy();
	}
}
