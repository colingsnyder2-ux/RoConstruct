// =============================================================================
// AutoRecover_008010c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_008010c0.cpp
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

// INFERRED: the object layout is minimal. It has a vptr at +0 and an owned pointer at +0x1c (0x97d7a0 - 0x97d784).
// INFERRED: 0x80b730 is the base-class vtable that the inlined ~BoundProp/~PropDescriptor chain stores.
// INFERRED: a dynamic atexit destructor can't be written under its mangled name here, so it uses the fn_ convention.
struct PropObj {
    void** vtbl;
    char pad[0x18];
    void* owned;
};

extern PropObj g_prop_SkyRt;        // 0x97d784 (Sky::prop_SkyRt)
extern void* g_vtbl_0080b730[];

extern "C" void fn_008010c0()
{
    if (g_prop_SkyRt.owned)
        operator delete(g_prop_SkyRt.owned);
    g_prop_SkyRt.vtbl = g_vtbl_0080b730;
}
