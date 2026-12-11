// =============================================================================
// AutoRecover_005ff4d0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/AutoRecover_005ff4d0.cpp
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

#include "v8datamodel/Mouse.h"

namespace RBX
{

// INFERRED: the target is the compiler-generated thunk
// Mouse::`vector deleting destructor'`adjustor{20}' (sub ecx,14h; jmp to
// Mouse's own vector deleting destructor). The destructor is implicit in the
// real header, so it cannot be defined out of line. Instead, local
// construction and destruction force the compiler to emit Mouse's vftable,
// its vector deleting destructor, and the adjustor thunk for the secondary
// base at offset 20.
void Local_005ff4d0_force()
{
    Mouse m;
}

}
