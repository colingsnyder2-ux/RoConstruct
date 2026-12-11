// =============================================================================
// Accoutrement__AutoRecover_005b2cf0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Accoutrement__AutoRecover_005b2cf0.cpp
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

// INFERRED: the target is a compiler-generated adjustor{68} thunk (sub ecx,0x44; jmp vector deleting dtor)
// INFERRED: as in the same-shape twin, the thunk is produced by defining the
// INFERRED: assumes the real header declares a virtual ~Accoutrement() that can be defined here.
#include "v8datamodel/Accoutrement.h"

namespace RBX
{

Accoutrement::~Accoutrement()
{
}

} // namespace RBX
