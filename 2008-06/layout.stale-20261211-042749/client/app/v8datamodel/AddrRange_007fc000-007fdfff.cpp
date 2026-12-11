// =============================================================================
// AutoRecover_007fccd0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/AddrRange_007fc000-007fdfff.cpp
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

#include <cstddef>

namespace RBX
{

class TextureId {};

namespace Reflection
{

// INFERRED: base descriptor class; its inline virtual dtor resets the vptr to the base vtable
class PropertyDescriptor {
public:
    PropertyDescriptor() {}
    virtual ~PropertyDescriptor() {}
    int pad[5];
};

// INFERRED: BoundProp<TextureId,1> owns a buffer pointer at offset 0x18
template<class T, int N>
class BoundProp : public PropertyDescriptor {
public:
    void* owned;
    BoundProp() : owned(0) {}
    virtual ~BoundProp()
    {
        if (owned)
            ::operator delete(owned);
    }
};

} // namespace Reflection

class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};

Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;

} // namespace RBX
