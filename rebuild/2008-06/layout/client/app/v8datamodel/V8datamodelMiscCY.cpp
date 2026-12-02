// =============================================================================
// V8datamodelMiscCY.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/V8datamodelMiscCY.cpp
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

// 005d18b0: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "v8datamodel/FlagStandService.h"
#include "util/Name.h"

template void RBX::Name::callDoDeclare<RBX::sFlagStandService>();

// INFERRED: static BoundProp layout: vptr at +0, heap-owned pointer at +0x18
extern "C" void* g_00979cd4;
extern "C" void* g_00979cbc;

// INFERRED: vtable address of the base class (0x80b730) written back by the dtor
extern "C" char g_0080b730[];

extern "C" void fn_007feef0(void)
{
    void* p = g_00979cd4;
    if (p) {
        operator delete(p);
    }
    g_00979cbc = (void*)g_0080b730;
}
