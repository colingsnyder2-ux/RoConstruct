// =============================================================================
// AutoRecover_007f12f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/util/unclassified/AutoRecover_007f12f0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "util/RunStateOwner.h"

// INFERRED: The constructor is emitted out of line in the target.
template<>
__declspec(noinline) RBX::Reflection::SignalDesc<RBX::RunService, void(float)>::SignalDesc(
    const char* name, const char* arg1name);

RBX::Reflection::SignalDesc<RBX::RunService, void(float)> event_Idled("Idled", "time");
