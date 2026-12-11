// =============================================================================
// AutoRecover_007ff1c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007ff1c0.cpp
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

// INFERRED: minimal stand-ins; real headers not available.
#include <new>

namespace RBX
{
struct TextureId {};
namespace Reflection
{
    struct DescriptorBase {
        virtual ~DescriptorBase() {}
        virtual void f1() {}
    };
    struct StringHolder : DescriptorBase {
        char pad[0x14];
        void* buffer; // INFERRED: offset 0x18
        StringHolder() : buffer(0) {}
        virtual ~StringHolder() {
            if (buffer)
                operator delete(buffer);
        }
    };
    template<class T, int N>
    struct BoundProp : StringHolder {
        BoundProp() {}
        virtual ~BoundProp() {}
    };
}
class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};
Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}
