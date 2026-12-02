// =============================================================================
// AutoRecover_008005b0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_008005b0.cpp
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

// INFERRED: static BoundProp<TextureId,1> RBX::Sky::prop_SkyRt atexit destructor.
extern "C" void __cdecl fn_006a067a(void* p);

struct BoundPropTextureIdSkyRt {
    void* vtable;
    char pad[0x18 - 4];
    void* heapPtr;
};

extern "C" BoundPropTextureIdSkyRt g_0097c800;
extern "C" char g_0080b730[];

extern "C" void fn_008005b0(void)
{
    if (g_0097c800.heapPtr)
        fn_006a067a(g_0097c800.heapPtr);
    g_0097c800.vtable = g_0080b730;
}
