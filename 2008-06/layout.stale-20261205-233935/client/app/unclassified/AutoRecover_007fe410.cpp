// =============================================================================
// AutoRecover_007fe410.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007fe410.cpp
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

#include <new>

namespace RBX
{
class TextureId {};
namespace Reflection
{

// INFERRED: minimal model of the descriptor base with a virtual destructor.
class Descriptor {
public:
    Descriptor() {}
    virtual ~Descriptor() {}
};

// INFERRED: intermediate property descriptor layer (fields up to +0x18)
class PropDescriptorBase : public Descriptor {
public:
    PropDescriptorBase() {}
    ~PropDescriptorBase() {}
    char pad[0x14];
};

template<class T, int N>
class BoundProp : public PropDescriptorBase {
public:
    BoundProp() : p(0) {}
    ~BoundProp()
    {
        if (p)
            ::operator delete(p);
    }
    void* p;   // +0x18
};

}

class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};

Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;

}
