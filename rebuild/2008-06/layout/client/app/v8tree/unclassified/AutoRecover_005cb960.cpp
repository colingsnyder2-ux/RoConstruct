// =============================================================================
// AutoRecover_005cb960.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/unclassified/AutoRecover_005cb960.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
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
