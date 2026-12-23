// =============================================================================
// ClassStaticsWorld.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/ClassStaticsWorld.cpp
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

#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8world/Contact2008.h"
#include "v8world/World2008.h"
#include "v8world/SpatialHash2008.h"
#include "v8world/ContactManager.h"

namespace RBX
{
	World::EThrottle World::environmentalThrottle = World::DefaultAuto; // 0097ac54 (.bss, 0)
	int SpatialHash::gridSize = 8;                                       // 009625ac (.data, initial 8)
	bool ContactManager::ignoreBool = false;                             // INFERRED: address unknown, zero
}
