// =============================================================================
// AutoRecover_00800150.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00800150.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: headers not shown; minimal local layout. Member at +0x1c is a heap pointer freed in the dtor, then the base vtable is restored.
namespace RBX
{
class TextureId {};
namespace Reflection
{
class PropDescriptorBase {
public:
    int pad[6]; // INFERRED: fills offsets 4..0x1b
    virtual ~PropDescriptorBase() {}
    virtual void anchor();
};
void PropDescriptorBase::anchor() {}
template <class T, int N>
class BoundProp : public PropDescriptorBase {
public:
    char* owned; // INFERRED: offset 0x1c, freed in dtor
    ~BoundProp() { delete owned; }
};
}
class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};
Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}
