// =============================================================================
// AutoRecover_007fe1e0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007fe1e0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: layout of the static BoundProp<TextureId,1> prop_SkyRt object:
// vtable at +0x00 (0x976cb0), a heap pointer at +0x18 (0x976cc8).
struct PropSkyRtLayout {
    const void* vtable;
    char pad[0x14];
    void* heapPtr;
};

extern PropSkyRtLayout g_00976cb0;
extern const char g_0080b730[];

extern "C" void __cdecl fn_007fe1e0(void)
{
    if (g_00976cb0.heapPtr)
        operator delete(g_00976cb0.heapPtr);
    g_00976cb0.vtable = g_0080b730;
}
