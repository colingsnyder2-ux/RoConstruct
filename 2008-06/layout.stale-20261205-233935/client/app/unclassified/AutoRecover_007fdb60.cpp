// =============================================================================
// AutoRecover_007fdb60.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007fdb60.cpp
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

// INFERRED: layout stand-ins for RBX::Reflection::BoundProp<TextureId,1>.

namespace RBX
{

class TextureId;

namespace Reflection
{

// INFERRED: polymorphic base whose (empty) destructor resets the vptr last.
class PropertyDescriptorBase {
public:
    virtual void describe() {}
    ~PropertyDescriptorBase() {}
protected:
    char pad_[0x14];          // +0x04 .. +0x17
};

// INFERRED: owning holder for the pointer at +0x18.
struct OwnedPtr {
    void* p;
    ~OwnedPtr() { if (p) operator delete(p); }
};

template<class T, int N>
class BoundProp : public PropertyDescriptorBase {
public:
    OwnedPtr owned;           // +0x18
};

} // namespace Reflection

class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};

Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;

} // namespace RBX
