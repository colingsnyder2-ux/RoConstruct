// =============================================================================
// AutoRecover_007f9070.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f9070.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <string>
#include <new>
#include <stdlib.h>

// INFERRED: global std::string object at 0x97da84 being dynamically initialized
extern "C" std::string g_0097da84;
// INFERRED: string literal data at 0x84da30 used as the initializer
extern "C" const char g_0084da30[];

// INFERRED: atexit destructor thunk for g_0097da84
extern "C" void __cdecl fn_008014b0(void);

extern "C" void __cdecl fn_007f9070(void)
{
    new (&g_0097da84) std::string(g_0084da30);
    atexit(fn_008014b0);
}
