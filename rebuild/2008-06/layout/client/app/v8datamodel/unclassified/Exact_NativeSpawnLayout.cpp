// =============================================================================
// Exact_NativeSpawnLayout.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/unclassified/Exact_NativeSpawnLayout.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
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
