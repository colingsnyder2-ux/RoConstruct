// =============================================================================
// AutoRecover_0045b160.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/util/unclassified/AutoRecover_0045b160.cpp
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

// INFERRED: the symbol is an unbounded char array (it mangles as char*, 3PADA); the original pushes its address as an immediate.
extern char sControllerService[];

// INFERRED: the original is a template member of Name; the disassembly shows a function-local
// static reference initialised with declare(sControllerService, -1).
template<>
const Name& Name::doDeclare<&sControllerService>()
{
    static const Name& n = Name::declare(sControllerService, -1);
    return n;
}

}
