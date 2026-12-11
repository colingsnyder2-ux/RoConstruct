// =============================================================================
// AutoRecover_00800210.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00800210.cpp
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

// INFERRED: no Sky.h / BoundProp header shown, so layout is local: vptr, 0x18 bytes of base fields, owned pointer at +0x1c.
// INFERRED: the dtor deletes the owned pointer, then resets the vptr to the base vtable (inlined base dtor).
struct PropDescriptorBase {
    int pad[6];
    virtual ~PropDescriptorBase() {}
};

struct BoundPropTextureId : PropDescriptorBase {
    void* owned;
    virtual ~BoundPropTextureId() {
        if (owned)
            operator delete(owned);
    }
};

static BoundPropTextureId prop_SkyRt;

extern "C" void fn_00800210()
{
    prop_SkyRt.~BoundPropTextureId();
}
