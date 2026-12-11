// =============================================================================
// AutoRecover_007ffe90.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007ffe90.cpp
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

// INFERRED: no headers available for BoundProp<TextureId,1>; layout from disassembly only.
#include <new>

struct PropObj {
    const void* vtbl;   // +0x00
    char pad[0x1c - 4];
    void* owned;        // +0x1c, deleted in dtor
};

extern PropObj g_0097b128;          // RBX::Sky::prop_SkyRt
extern const char g_0080b730[];     // base descriptor vtable

extern "C" void fn_007ffe90(void)
{
    if (g_0097b128.owned)
        operator delete(g_0097b128.owned);
    g_0097b128.vtbl = g_0080b730;
}
