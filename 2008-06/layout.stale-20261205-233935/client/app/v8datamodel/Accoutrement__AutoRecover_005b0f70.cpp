// =============================================================================
// Accoutrement__AutoRecover_005b0f70.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Accoutrement__AutoRecover_005b0f70.cpp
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

#include "v8datamodel/Accoutrement.h"

namespace RBX
{

// INFERRED: the target is the compiler-generated thunk
// `Accoutrement::`vector deleting destructor'`adjustor{20}'`.
// It does `sub ecx,14h` and jumps to Accoutrement's own vector deleting
// destructor. Defining the destructor out of line against the real header
// makes the compiler emit the vector deleting destructor and its adjustor
// thunk.
Accoutrement::~Accoutrement()
{
}

}
