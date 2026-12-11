// =============================================================================
// AutoRecover_007ff900.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007ff900.cpp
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

// INFERRED: no headers available, so the types are minimal local stand-ins.
// INFERRED: vptr at +0, a member with a destructor at +0x1c that frees a heap pointer.
// INFERRED: nothrow destructor chain, since the original has no EH frame.
namespace RBX
{
class TextureId {};
namespace Reflection
{
class PropDescriptor {
public:
    int pad[6];
    PropDescriptor() { pad[0] = 0; }
    virtual ~PropDescriptor() throw() {}
    virtual void f() {}
};
struct Holder {
    char* p;
    Holder() : p(0) {}
    ~Holder() throw() { if (p) delete p; }
};
template<class T, int N>
class BoundProp : public PropDescriptor {
public:
    Holder storage; // INFERRED: member at +0x1c, destroyed before the base vptr reset
    virtual ~BoundProp() throw() {}
    virtual void f() {}
};
}
class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};
Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}
