// =============================================================================
// tool__AutoRecover_005fe630.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/tool__AutoRecover_005fe630.cpp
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

#include "v8datamodel/Tool.h"

// INFERRED: the target is the compiler-generated adjustor thunk
// (this -= 16; jmp RBX::Tool::`vector deleting destructor') for the secondary-base
// vtable slot of RBX::Tool. It is emitted when the real class's virtual destructor
// is defined, so the destructor is defined here using the real header.

namespace RBX
{

// INFERRED: assumes Tool.h declares a virtual ~Tool() that is not defined inline.
Tool::~Tool()
{
}

} // namespace RBX
