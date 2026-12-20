// =============================================================================
// PropertyDescriptorBase_dtor.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/PropertyDescriptorBase_dtor.cpp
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

namespace RBX
{
class TextureId {};

namespace Reflection
{

// INFERRED: polymorphic base descriptor; its destructor resets the vtable pointer at offset 0
class PropertyDescriptorBase {
public:
    virtual void describe() {}
    int pad[5];
    ~PropertyDescriptorBase() {}
};

// INFERRED: owns a heap pointer at offset 0x18, deleted in the destructor
template<class T, int N>
class BoundProp : public PropertyDescriptorBase {
public:
    void* owned;
    BoundProp() : owned(0) {}
    ~BoundProp() {
        if (owned)
            operator delete(owned);
    }
};

}

class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};

Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;

}
