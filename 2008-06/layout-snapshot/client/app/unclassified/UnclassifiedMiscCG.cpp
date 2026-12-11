// =============================================================================
// AutoRecover_00800530.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00800530.cpp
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

// INFERRED: minimal local BoundProp layout. Binary shows the dtor deleting a pointer at +0x18, then resetting the vptr to the base vtable.
namespace RBX
{
namespace Reflection
{
struct PropDescriptorBase {
    virtual ~PropDescriptorBase() {}
    int pad[5];  // INFERRED: fills +0x04..+0x17
};
template<typename T, int N>
struct BoundProp : PropDescriptorBase {
    void* owned;  // INFERRED: +0x18, deleted in dtor
    virtual ~BoundProp() { if (owned) operator delete(owned); }
};
}
struct Rocket {
    static Reflection::BoundProp<float, 1> prop_TurnP;
};
Reflection::BoundProp<float, 1> Rocket::prop_TurnP;
}
