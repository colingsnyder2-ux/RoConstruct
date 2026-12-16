// =============================================================================
// LiveAGridAndRakStatics.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/LiveAGridAndRakStatics.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "util/Vector3int32.h"
#include "v8world/SpatialHash2008.h"
#include <math.h>

// INFERRED: layout of RakNet SystemAddress (tools/rbxgs raknet30 RakNetTypes.h): uint32 binaryAddress, uint16 port.
struct SystemAddress { unsigned int binaryAddress; unsigned short port; };
extern const SystemAddress UNASSIGNED_SYSTEM_ADDRESS;
const SystemAddress UNASSIGNED_SYSTEM_ADDRESS = { 0xFFFFFFFF, 0xFFFF };

namespace RBX
{
	// INFERRED: scalar analog of sub_00659460's per-axis math; the caller (ExSpatialHash::computeMinMax) has no recovered source.
	int exToGrid(float value, int level)
	{
		double scale = 1.0 / (double)(SpatialHash::gridSize << level);
		return (int)floor((float)(value * scale));
	}
}
