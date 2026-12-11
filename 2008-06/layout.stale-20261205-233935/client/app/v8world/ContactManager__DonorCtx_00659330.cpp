// =============================================================================
// ContactManager__DonorCtx_00659330.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/ContactManager__DonorCtx_00659330.cpp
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

bool __cdecl intersects(const RBX::Vector3int32* a, const RBX::Vector3int32* b)
{
    if (a[0].x <= b[1].x &&
        a[0].y <= b[1].y &&
        a[0].z <= b[1].z &&
        a[1].y >= b[0].y &&
        a[1].x >= b[0].x &&
        a[1].z >= b[0].z)
        return true;
    return false;
}
