// =============================================================================
// AutoRecover_007ff940.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007ff940.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: no native headers available; local stand-ins reproduce the layout.
// INFERRED: the heap pointer at +0x18 is a member object whose dtor frees it with a null check,
#include <new>
namespace RBX
{
class TextureId;
namespace Reflection
{
class Descriptor {
public:
    virtual ~Descriptor() {}
    int pad[5];
};
struct Owned {
    char* p;
    Owned() : p(0) {}
    ~Owned() { if (p) operator delete(p); }
};
template <class T, bool B>
class BoundProp : public Descriptor {
public:
    BoundProp() {}
    ~BoundProp() {}
    Owned owned; // INFERRED: member at +0x18
};
}
class Sky {
public:
    static Reflection::BoundProp<TextureId, true> prop_SkyRt;
};
Reflection::BoundProp<TextureId, true> Sky::prop_SkyRt;
}
