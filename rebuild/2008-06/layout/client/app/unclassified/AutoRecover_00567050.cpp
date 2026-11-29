// =============================================================================
// AutoRecover_00567050.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00567050.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "selection-iterators/v8datamodel/Selection.h"

// INFERRED: the target is the compiler-generated adjustor thunk
// (this -= 16; jmp Selection::`vector deleting destructor') for the
// secondary-base vtable slot of RBX::Selection. The real class comes from the
// header, so defining its destructor makes the compiler emit the vtable, the
// vector deleting destructor and this thunk.
namespace RBX
{

Selection::~Selection()
{
}

} // namespace RBX
