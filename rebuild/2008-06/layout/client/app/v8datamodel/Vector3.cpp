// =============================================================================
// AutoRecover_005a08f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/AutoRecover_005a08f0.cpp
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

// INFERRED: no class header excerpt was provided, so the include path below is a guess.
// The target is the compiler-generated adjustor{16} thunk (this -= 16; jmp the real
// vector deleting destructor) for the secondary-base vtable slot. Explicitly
// instantiating the real template makes the compiler emit it, so no class is redefined here.
#include "v8datamodel/Workspace.h"

// INFERRED: the previous attempt failed because sWorkspace is declared as an array
// (char[]), so &sWorkspace has type char(*)[]. The template parameter is a
// const char*, so the array name is passed directly and decays to a pointer.
template class RBX::DescribedNonCreatable<RBX::Workspace, RBX::RootInstance, RBX::sWorkspace>;
