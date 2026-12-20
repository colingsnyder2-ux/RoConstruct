// =============================================================================
// BoundProp_TextureId_dtor.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/BoundProp_TextureId_dtor.cpp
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

// INFERRED: minimal stand-in for RBX::TextureId (only used as template argument here)
class TextureId {};

namespace Reflection
{

// INFERRED: base descriptor class; its vtable (0x80b730) is restored at the end
// of the inlined destructor chain. Layout: vptr at +0, 0x18 bytes of state.
class PropertyDescriptor
{
public:
    PropertyDescriptor();                 // INFERRED: defined elsewhere
    virtual ~PropertyDescriptor() {}
    char pad[0x18];
};

// INFERRED: BoundProp owns a heap buffer at +0x1c which is freed on destruction.
template<class V, int replicate>
class BoundProp : public PropertyDescriptor
{
public:
    BoundProp();                          // INFERRED: defined elsewhere
    ~BoundProp()
    {
        if (owned)
            operator delete(owned);
    }
    void* owned;
};

} // namespace Reflection

class Sky
{
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};

Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;

} // namespace RBX
