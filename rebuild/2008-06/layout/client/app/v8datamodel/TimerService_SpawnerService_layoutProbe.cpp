// =============================================================================
// TimerService_SpawnerService_layoutProbe.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/TimerService_SpawnerService_layoutProbe.cpp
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

#include <stddef.h>
#include "v8datamodel/TimerService.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/SpawnLocation.h"

struct NativeSpawnLayout
{
	typedef char RunService[offsetof(RBX::TimerService, runService) == 0x134 ? 1 : -1];
	typedef char Items[offsetof(RBX::TimerService, items) == 0x13c ? 1 : -1];
	typedef char Spawners[offsetof(RBX::SpawnerService, spawners) == 0x130 ? 1 : -1];
#ifdef NATIVE_SPAWNLOCATION_LAYOUT
	typedef char TeamColor[offsetof(RBX::SpawnLocation, teamColor) == 0x3e8 ? 1 : -1];
	typedef char SpawnerTouched[offsetof(RBX::SpawnLocation, spawnerTouched) == 0x3ec ? 1 : -1];
	typedef char Neutral[offsetof(RBX::SpawnLocation, neutral) == 0x400 ? 1 : -1];
	typedef char AllowTeamChange[offsetof(RBX::SpawnLocation, allowTeamChangeOnTouch) == 0x401 ? 1 : -1];
	typedef char Duration[offsetof(RBX::SpawnLocation, duration) == 0x404 ? 1 : -1];
#endif
};

size_t nativeTimerServiceSize() { return sizeof(RBX::TimerService); }
size_t nativeSpawnerServiceSize() { return sizeof(RBX::SpawnerService); }
size_t nativeSpawnInstanceSize() { return sizeof(RBX::Instance); }
