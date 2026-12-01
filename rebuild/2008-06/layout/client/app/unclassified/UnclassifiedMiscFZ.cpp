// =============================================================================
// AutoRecover_008001d0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_008001d0.cpp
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

// INFERRED: minimal local types; layout from disassembly (member pointer at +0x1c deleted, then base vtable restored).
namespace RBX
{
class TextureId {};
namespace Reflection
{
struct PropDescriptor {
    virtual ~PropDescriptor() {}
    int pad[6]; // INFERRED: fields up to +0x1c
};
template <class T, int B>
struct BoundProp : PropDescriptor {
    void* p; // INFERRED: owned pointer at +0x1c
    BoundProp() : p(0) {}
    ~BoundProp() { delete (char*)p; }
};
}
struct Sky {
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};
Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}
