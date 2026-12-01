// =============================================================================
// AutoRecover_007fef30.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007fef30.cpp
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

// INFERRED: minimal stand-in for BoundProp<TextureId,1> layout: vtable at +0, owned pointer at +0x18.
#include <new>

extern "C" char g_0080b730[]; // INFERRED: base class vtable symbol

struct PropStandIn {
    const void* vtable;
    char pad[0x14];
    void* owned;
};

extern "C" PropStandIn g_00979cd8; // INFERRED: RBX::Sky::prop_SkyRt

extern "C" void __cdecl fn_007fef30()
{
    void* p = g_00979cd8.owned;
    if (p)
        operator delete(p);
    g_00979cd8.vtable = g_0080b730;
}
