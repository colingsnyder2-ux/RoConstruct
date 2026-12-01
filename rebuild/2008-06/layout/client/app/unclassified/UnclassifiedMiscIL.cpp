// =============================================================================
// AutoRecover_007ff010.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007ff010.cpp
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

// INFERRED: minimal layout model of BoundProp<TextureId,1> static object.
struct PropBase {
    virtual ~PropBase() {}
    char pad[0x14];
};

struct BoundPropLayout : PropBase {
    void* owned; // at +0x18 (0x979ea4 - 0x979e8c)
    virtual ~BoundPropLayout() {
        if (owned)
            ::operator delete(owned);
    }
};

extern BoundPropLayout g_00979e8c;

// INFERRED: dynamic atexit destructor of Sky::prop_SkyRt
extern "C" void fn_007ff010(void)
{
    g_00979e8c.BoundPropLayout::~BoundPropLayout();
}
