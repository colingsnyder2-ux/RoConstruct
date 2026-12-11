// =============================================================================
// AutoRecover_008006d0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_008006d0.cpp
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

// INFERRED: no Sky.h / BoundProp header available; header-free analog.
// INFERRED: the target frees a heap pointer at +0x18 with operator delete, then stores the base vtable (0x80b730). That matches an inlined member dtor followed by an inlined base dtor.
// INFERRED: the owned pointer is a member object with its own inline dtor. The derived class has no explicit dtor, so the compiler inlines the whole chain into the atexit stub.
namespace RBX
{
class TextureId {};
namespace Reflection
{
class PropDescriptorBase {
public:
    int f04, f08, f0c, f10, f14;
    PropDescriptorBase();
    virtual ~PropDescriptorBase() {}
};
struct OwnedPtr {
    void* p;
    ~OwnedPtr() { if (p) delete (char*)p; }
};
template <class T, int N>
class BoundProp : public PropDescriptorBase {
public:
    OwnedPtr owned;
    BoundProp();
};
}
class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};
Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}
