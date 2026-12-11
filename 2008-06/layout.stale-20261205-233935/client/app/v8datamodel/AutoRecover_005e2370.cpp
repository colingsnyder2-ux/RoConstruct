// =============================================================================
// AutoRecover_005e2370.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/AutoRecover_005e2370.cpp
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

#include "v8datamodel/Lighting2008.h"
#include "util/RunStateOwner.h"

extern "C" char g_0097a99c[];
extern "C" int fn_004651c0(int a1);

namespace RBX
{

// INFERRED: the stored field is colorShiftBottom, despite the function name.
void Lighting::setAmbientBottom(G3D::Color3 value)
{
	if (value != colorShiftBottom)
	{
		colorShiftBottom = value;
		raisePropertyChanged(*reinterpret_cast<const Reflection::PropertyDescriptor*>(g_0097a99c));
		fireLightingChanged(false);
		RunService* runService = reinterpret_cast<RunService*>(fn_004651c0(reinterpret_cast<int>(this)));
		if (runService)
			runService->invalidateRunViews();
	}
}

}
