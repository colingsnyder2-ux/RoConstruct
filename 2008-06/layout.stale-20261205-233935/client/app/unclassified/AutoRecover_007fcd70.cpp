// =============================================================================
// AutoRecover_007fcd70.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007fcd70.cpp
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

// INFERRED: minimal stand-ins reproducing the mangled names and layout of
// RBX::Sky::prop_SkyRt (BoundProp<TextureId,1>). The class layout is inferred
// from the disassembly: vptr at +0, a heap pointer at +0x18 that is deleted,
// then the vptr is reset to the base vtable.

namespace RBX
{

class TextureId
{
};

namespace Reflection
{

// INFERRED: base descriptor class; its inline destructor only resets the vptr.
class PropertyDescriptor
{
public:
    PropertyDescriptor() {}
    virtual ~PropertyDescriptor() {}
    char pad[0x14];
};

// INFERRED: member at +0x18 whose destructor frees a heap buffer.
struct HeapHolder
{
    void* p;
    HeapHolder() : p(0) {}
    ~HeapHolder()
    {
        if (p)
            ::operator delete(p);
    }
};

template<class T, int N>
class BoundProp : public PropertyDescriptor
{
public:
    HeapHolder holder; // +0x18
    BoundProp() {}
    virtual ~BoundProp() {}
};

} // namespace Reflection

class Sky
{
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};

Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;

} // namespace RBX
