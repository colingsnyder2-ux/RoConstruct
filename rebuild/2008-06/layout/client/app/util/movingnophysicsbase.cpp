// =============================================================================
// movingnophysicsbase.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/movingnophysicsbase.cpp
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

// INFERRED: RBX::Velocity::sub_0066eb30 (placeholder name for 0066eb30 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/Velocity.h"

namespace RBX {

Velocity& Velocity::sub_0066eb30(const G3D::Vector3& _linear)
{
	linear = _linear;
	rotational = G3D::Vector3::zero();
	return *this;
}

}

// 2008-06 native 0066eb30 (HUMAN unit, MovingNoPhysicsBase family): constructs a 24-byte record from a Vector3: the vector copied
// to +0, the G3D::Vector3::zero() function-local static (init flag 0096f050 bit 0, floats 0096f044..4c) copied to +0xc.
// INFERRED: record name and member names; layout and the zero() copy from the disassembly and the mined analog src/2008-06/0066eb30.cpp.
#include <G3D/Vector3.h>

// INFERRED: the exe's G3D::Vector3::zero() is an inline function-local static (flag 0096f050 bit 0); the unit-local helper
// reproduces that shape because this build's G3D declares zero() out of line.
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
