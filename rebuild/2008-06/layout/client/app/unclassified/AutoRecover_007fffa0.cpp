// =============================================================================
// AutoRecover_007fffa0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007fffa0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: the layout is guessed. The object at 0x97b7fc has a vtable at +0, and a heap pointer at +0x18 (0x97b814) that the base destructor frees. 0x80b730 is the base-class vtable that the derived destructor stores during teardown.
#include <new>

namespace RBX
{
class TextureId {};

namespace Reflection
{
class PropDescriptorBase {
public:
    PropDescriptorBase() : owned(0) {}
    virtual ~PropDescriptorBase() { if (owned) operator delete(owned); }
    int pad[5]; // INFERRED: fills the gap between the vtable and the pointer at +0x18
    void* owned;
};

template<class T, int N>
class BoundProp : public PropDescriptorBase {
public:
    BoundProp() {}
    virtual ~BoundProp() {}
};
}

class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};

Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}
