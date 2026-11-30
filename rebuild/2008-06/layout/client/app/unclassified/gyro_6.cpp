// =============================================================================
// AutoRecover_008006b0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_008006b0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: BoundProp<TextureId,1> derives from a polymorphic base; dtor frees owned ptr at +0x18,
namespace RBX
{
class TextureId;
namespace Reflection
{
class PropBase {
public:
    virtual ~PropBase() {}
    int pad[5]; // INFERRED: +4..+0x14, untouched by dtor
};
template <class T, int N>
class BoundProp : public PropBase {
public:
    virtual ~BoundProp() { if (owned) ::operator delete(owned); }
    void* owned; // +0x18
};
}
class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};
Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}
