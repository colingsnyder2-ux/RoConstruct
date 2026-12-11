// =============================================================================
// AutoRecover_00800270.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00800270.cpp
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

extern "C" char g_0080b730[];   // INFERRED: unnamed global at 0x0080b730 in the original
// INFERRED: static BoundProp<TextureId,1> destructor frees a heap pointer member
// (global at 0x97be78), then resets a vtable pointer (global at 0x97be5c = ((int)&g_0080b730)).
// Modeled as raw globals since the BoundProp layout is not available here.
extern "C" void fn_006a067a(void* p);

struct BoundPropTexLayout {
    void* vtbl;                 // at 0x97be5c
    char pad[0x18 - 4];
    void* heapPtr;              // at 0x97be78
};

extern BoundPropTexLayout g_prop_SkyRt;

static void __cdecl dtor_prop_SkyRt()
{
    if (g_prop_SkyRt.heapPtr)
        fn_006a067a(g_prop_SkyRt.heapPtr);
    g_prop_SkyRt.vtbl = (void*)((int)&g_0080b730);
}
