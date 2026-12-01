// =============================================================================
// AutoRecover_007fcff0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007fcff0.cpp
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

// INFERRED: layout modeled from the mangled name and the disassembly; no headers available.
#include <new>

namespace RBX
{
class TextureId {};
namespace Reflection
{
// INFERRED: base descriptor; its vtable is the one at 0x80b730.
// The empty virtual destructor only restores the vtable pointer.
struct DescBase {
    virtual ~DescBase() {}
    int pad[5];
};
// INFERRED: 'owned' is the buffer at offset 0x18 (0x9748c8 - 0x9748b0).
template <class T, int N>
struct BoundProp : DescBase {
    void* owned;
    virtual ~BoundProp()
    {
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
