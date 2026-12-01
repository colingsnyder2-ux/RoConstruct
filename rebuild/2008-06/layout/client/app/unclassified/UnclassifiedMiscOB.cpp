// =============================================================================
// AutoRecover_007ffd90.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007ffd90.cpp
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

// INFERRED: layouts below are minimal stand-ins; the real headers are not available.
// INFERRED: original dtor frees the member with an explicit null check before operator delete
#include <new>
namespace RBX
{
class TextureId {};
namespace Reflection
{
class Descriptor {
    int pad[6]; // INFERRED: fills offsets 0x04..0x1b
public:
    virtual ~Descriptor() throw() {}
    virtual void f1();
};
template <class T, int B>
class BoundProp : public Descriptor {
public:
    void* owned; // INFERRED: freed in dtor, at +0x1c
    ~BoundProp() throw() {
        if (owned)
            ::operator delete(owned);
    }
    BoundProp();
};
} // namespace Reflection

class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};

Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
} // namespace RBX
