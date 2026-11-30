// =============================================================================
// AutoRecover_007f2780.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f2780.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "G3D/VAR.h"
#include <new>
#include <stdlib.h>

#pragma optimize("g", off)

extern "C" G3D::VAR g_00973908;
extern "C" void __cdecl fn_007fc6b0();

extern "C" void __cdecl fn_007f2780()
{
    new (&g_00973908) G3D::VAR();
    atexit(fn_007fc6b0);
}
