// =============================================================================
// RunService.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/RunService.cpp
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

// INFERRED: RBX::RunService::sub_005550a0 (placeholder name for 005550a0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/RunStateOwner.h"

void RBX::RunService::sub_005550a0(double throttle)
{
    boost::mutex::scoped_lock lock(viewMutex);
    for (std::map<IRunView*, bool>::iterator it = views.begin(); it != views.end(); ++it)
        it->first->AdjustThrottle(throttle);
}
