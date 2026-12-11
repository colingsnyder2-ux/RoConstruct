// =============================================================================
// AutoRecover_007ffc30.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007ffc30.cpp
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

// INFERRED: BoundProp<TextureId,1> layout from disassembly: object at 0x97b414,
// INFERRED: owned type has an empty non-trivial dtor, so delete keeps its null check.
extern "C" char g_vtbl_0080b730[];

struct OwnedValue {
    int v;
    ~OwnedValue() {}
};

struct BoundPropTextureIdLayout {
    void* vtbl;
    int pad[5];
    OwnedValue* owned;
};

BoundPropTextureIdLayout prop_SkyRt;

// dynamic atexit destructor for Sky::prop_SkyRt
extern "C" void fn_007ffc30(void)
{
    delete prop_SkyRt.owned;
    prop_SkyRt.vtbl = g_vtbl_0080b730;
}
