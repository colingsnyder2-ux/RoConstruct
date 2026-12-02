// =============================================================================
// AutoRecover_007ffe50.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007ffe50.cpp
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

// INFERRED: base with virtual dtor (vtable 0x80b730), derived owns a pointer at +0x18.
struct PropBase {
    int pad[5];
    virtual ~PropBase() {}
};

struct BoundPropTextureId : PropBase {
    int* owned; // INFERRED: offset 0x18 (global 0x97b240 minus 0x97b228)
    ~BoundPropTextureId() { if (owned) delete owned; }
};

BoundPropTextureId prop_SkyRt;

extern "C" void __cdecl fn_007ffe50(void)
{
    prop_SkyRt.~BoundPropTextureId();
}
