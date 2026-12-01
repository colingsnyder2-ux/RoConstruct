// =============================================================================
// AutoRecover_007fcf10.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007fcf10.cpp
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

// INFERRED: local stand-in types; the real headers were not available.
#include <new>

namespace RBX
{
struct TextureId {};

namespace Reflection
{

class Descriptor {
public:
    char pad[20]; // INFERRED: fields that place the owned pointer at +0x18
    virtual ~Descriptor() {}
};

template <class T, int B>
class BoundProp : public Descriptor {
public:
    void* owned; // INFERRED: heap member at 0x974584 (object at 0x97456c)
    BoundProp() : owned(0) {}
    ~BoundProp() {
        if (owned)
            operator delete(owned);
    }
};

} // namespace Reflection

class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};

Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;

} // namespace RBX
