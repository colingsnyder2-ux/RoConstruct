// =============================================================================
// AutoRecover_0045b6d0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/util/unclassified/AutoRecover_0045b6d0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "util/Name.h"

namespace RBX
{

// INFERRED: the mangled type PADA with a $1 template argument matches an unsized char array (MSVC encodes arrays as PAD), so the template argument is the array decaying to a pointer.
extern char sControllerService[];

// INFERRED: callDoDeclare tail-jumps to the shared declare routine at 0x45b160, so an explicit instantiation reproduces it.
template void Name::callDoDeclare<sControllerService>();

}
