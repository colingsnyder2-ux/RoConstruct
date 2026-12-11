// =============================================================================
// AutoRecover_005caa70.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/AutoRecover_005caa70.cpp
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

#include "util/Object.h"
#include "v8tree/Instance.h"

namespace RBX
{

// INFERRED: the target is the compiler-generated thunk
// FactoryProduct<ControllerService,Instance,&sControllerService>::
// `vector deleting destructor'`adjustor{20}'.
// It does `sub ecx,14h` and jumps to the primary vector deleting destructor.
// INFERRED: the include paths and the forward declaration below are guesses,
// because the real ControllerService header was not shown.
// INFERRED: the compiler reported that the template's name parameter is a
// plain `const char*`, so the argument is passed as a char array that decays
// to a pointer, not as the address of a char* variable.

class ControllerService;
extern char sControllerService[];

// Explicit instantiation emits the vftable and the adjustor{20} thunk.
template class FactoryProduct<ControllerService, Instance, sControllerService>;

}
