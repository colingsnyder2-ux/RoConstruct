// =============================================================================
// AutoRecover_007fce10.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007fce10.cpp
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

// INFERRED: the original headers were not available, so the types below are minimal
namespace RBX
{
class TextureId {};
namespace Reflection
{
struct DescriptorBase {
    virtual __forceinline ~DescriptorBase() {}
    char pad[0x18];
};
template <class T, bool B>
class BoundProp : public DescriptorBase {
public:
    char* ptr;
    BoundProp() : ptr(0) {}
    __forceinline ~BoundProp() {
        if (ptr)
            delete ptr;
    }
};
}
class Sky {
public:
    static Reflection::BoundProp<TextureId, true> prop_SkyRt;
};
Reflection::BoundProp<TextureId, true> Sky::prop_SkyRt;
}
