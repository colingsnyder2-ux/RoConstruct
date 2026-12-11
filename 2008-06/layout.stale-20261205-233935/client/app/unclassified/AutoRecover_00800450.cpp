// =============================================================================
// AutoRecover_00800450.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00800450.cpp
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

// INFERRED: static-destructor for BoundProp<TextureId,1> Sky::prop_SkyRt; the
namespace RBX
{
namespace Reflection
{
struct PropVTable {};
extern PropVTable g_vtbl_80b730; // INFERRED: base-class vtable at 0x80b730
template <class T, int N>
struct BoundProp {
    void* vtbl;   // 0x97c094
    char pad[0x14]; // INFERRED: padding up to the owned pointer
    void* owned;  // 0x97c0ac
    ~BoundProp() {
        if (owned)
            ::operator delete(owned);
        vtbl = &g_vtbl_80b730;
    }
};
}
struct TextureId {};
struct Sky {
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};
Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}
