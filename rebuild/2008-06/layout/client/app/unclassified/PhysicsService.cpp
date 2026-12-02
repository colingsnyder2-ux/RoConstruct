// =============================================================================
// PhysicsService.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/PhysicsService.cpp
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

// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/engine-world
#include "v8world/World.h"
#include "v8datamodel/PhysicsService.h"
#include "v8datamodel/Workspace.h"

namespace RBX
{
// Only the four RTTI-proven World notifier bases are used here.
// The engine-world profile's complete World lifetime remains unproven.
void PhysicsService::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
{
    if (Workspace* workspace = ServiceProvider::find<Workspace>(oldProvider)) {
        World* world = workspace->getWorld();
        Notifier<World, AssemblyPhysicsOn>::disconnect(world, this);
        Notifier<World, AssemblyPhysicsOff>::disconnect(world, this);
    }
    if (Workspace* workspace = ServiceProvider::find<Workspace>(newProvider)) {
        World* world = workspace->getWorld();
        Notifier<World, AssemblyPhysicsOn>::connect(world, this);
        Notifier<World, AssemblyPhysicsOff>::connect(world, this);
    }
}

}
