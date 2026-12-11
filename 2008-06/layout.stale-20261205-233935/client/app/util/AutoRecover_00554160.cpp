// =============================================================================
// AutoRecover_00554160.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/AutoRecover_00554160.cpp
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

extern "C" char g_0080b716[];   // INFERRED: unnamed global at 0x0080b716 in the original
// INFERRED: header path for RBX::Name; the global at 0x9739d0 is a pointer to the null Name.
#include "util/Name.h"

const RBX::Name* g_009739d0;

void initNullName()
{
    // INFERRED: string literal at ((int)&g_0080b716) is the null name text (likely "")
    g_009739d0 = &RBX::Name::declare((const char*)((int)&g_0080b716), 0);
}
