// =============================================================================
// AutoRecover_007ffad0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007ffad0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: layouts below are minimal stand-ins; member at +0x18 is a heap pointer deleted in ~BoundProp
namespace RBX
{
struct TextureId { int a; };
namespace Reflection
{
struct Descriptor {
    Descriptor();            // INFERRED: out-of-line ctor so the static needs dynamic init
    virtual ~Descriptor() {}
    int base[5];             // INFERRED: fills +4..+0x18
};
struct Slot { int x; };
template<class T, int N>
struct BoundProp : Descriptor {
    Slot* slot;              // INFERRED: owned pointer at +0x18
    BoundProp() { slot = new Slot; }  // INFERRED: forces the dynamic atexit destructor
    ~BoundProp() { delete slot; }
};
}
struct Sky {
    static Reflection::BoundProp<TextureId, 1> prop_SkyDn;
};
Reflection::BoundProp<TextureId, 1> Sky::prop_SkyDn;
}
