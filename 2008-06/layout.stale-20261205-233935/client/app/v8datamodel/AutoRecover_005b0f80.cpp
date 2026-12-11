// =============================================================================
// AutoRecover_005b0f80.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/AutoRecover_005b0f80.cpp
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

#include <new>
#include "v8datamodel/Accoutrement.h"

// INFERRED: the target is the compiler-generated adjustor{304} thunk
// (sub ecx,0x130; jmp) for the vector deleting destructor of
// RBX::Accoutrement. The thunk has no source of its own, so, as in the
// twin, this helper constructs an Accoutrement to force the vftable and
// thunk to be emitted.
// The global placement new (::new) bypasses any private class-level
// operator new/delete.
RBX::Accoutrement* createAccoutrementForVtable()
{
    void* mem = ::operator new(sizeof(RBX::Accoutrement));
    return ::new (mem) RBX::Accoutrement();
}
