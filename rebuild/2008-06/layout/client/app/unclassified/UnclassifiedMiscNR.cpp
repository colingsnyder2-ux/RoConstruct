// =============================================================================
// AutoRecover_007fe600.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007fe600.cpp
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

// INFERRED: layout of the BoundProp object as seen by the atexit destructor:
// vtable at +0x00, a heap-owned pointer at +0x18.
struct BoundPropLayout {
    void* vtable;
    int pad[5];
    void* owned;
};

extern "C" BoundPropLayout g_00977734;
// INFERRED: base-class vtable symbol written back during destruction
extern "C" void* g_0080b730[];

extern "C" void __cdecl fn_007fe600(void)
{
    // INFERRED: the dynamic atexit destructor deletes the owned member, then resets the vtable
    void* p = g_00977734.owned;
    if (p) {
        ::operator delete(p);
    }
    g_00977734.vtable = (void*)g_0080b730;
}
