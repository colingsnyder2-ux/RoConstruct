// =============================================================================
// AutoRecover_00800310.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00800310.cpp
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

// INFERRED: BoundProp<TextureId,1> object at 0x97bf20 (vptr at +0, owned pointer at +0x18);
// INFERRED: globals are modelled as raw extern slots because no native header declares the object.
#include <new>

extern void* g_0097bf20;
extern void* g_0097bf38;
extern char g_0080b730[];

extern "C" void fn_00800310(void)
{
    if (g_0097bf38)
        ::operator delete(g_0097bf38);
    g_0097bf20 = g_0080b730;
}
