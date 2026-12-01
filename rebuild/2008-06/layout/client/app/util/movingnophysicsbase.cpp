// =============================================================================
// Inferred_0066eb30.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/Inferred_0066eb30.cpp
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

namespace RBX
{

Velocity& Velocity::sub_0066eb30(const G3D::Vector3& _linear)
{
	linear = _linear;
	rotational = G3D::Vector3::zero();
	return *this;
}

}
