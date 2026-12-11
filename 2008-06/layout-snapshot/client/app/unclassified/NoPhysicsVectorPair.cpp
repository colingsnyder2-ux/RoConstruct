// =============================================================================
// NoPhysicsVectorPair.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/NoPhysicsVectorPair.cpp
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

// INFERRED: record name and member names; layout and the zero() copy from the disassembly and the mined analog src/2008-06/0066eb30.cpp.
#include <G3D/Vector3.h>

// INFERRED: the exe's G3D::Vector3::zero() is an inline function-local static (flag 0096f050 bit 0); the unit-local helper
static const G3D::Vector3& inlineZero()
{
    static const G3D::Vector3 zero(0, 0, 0);
    return zero;
}

struct NoPhysicsVectorPair
{
    G3D::Vector3 value;
    G3D::Vector3 rate;
    NoPhysicsVectorPair* init(const G3D::Vector3& v);   // 0066eb30 (this-returning constructor body)
};

NoPhysicsVectorPair* NoPhysicsVectorPair::init(const G3D::Vector3& v)
{
    value = v;
    rate = inlineZero();
    return this;
}
