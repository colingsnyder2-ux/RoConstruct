// =============================================================================
// AutoRecover_005cb960.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/AutoRecover_005cb960.cpp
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

#include "v8tree/Instance.h"
#include "v8datamodel/UserController.h"

namespace RBX
{

// INFERRED: explicit instantiation makes the compiler emit the
// `vector deleting destructor'`adjustor{16}' thunk (this -= 16; jmp ...)
// for the secondary-base vtable slot of FactoryProduct<ControllerService,...>.
// The previous failure came from including util/Object.h through two different
// include paths, so only the standard header paths are used now.
template class FactoryProduct<ControllerService, Instance, sControllerService>;

} // namespace RBX
