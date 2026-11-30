// =============================================================================
// AutoRecover_007ffeb0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007ffeb0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: no headers given; layout reconstructed from disassembly only.
namespace RBX
{
struct TextureId {};
namespace Reflection
{
struct DescriptorBase {
    int pad[5]; // INFERRED: fills +4..+0x18
    virtual ~DescriptorBase() {}
};
struct OwnedPtr {
    char* p;
    ~OwnedPtr() { delete p; }
};
template <class T, int N>
struct BoundProp : DescriptorBase {
    OwnedPtr owned; // INFERRED: member at +0x18 deleted in dtor
    BoundProp() { owned.p = 0; }
    ~BoundProp() {}
};
} // namespace Reflection
struct Sky {
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};
Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
} // namespace RBX
