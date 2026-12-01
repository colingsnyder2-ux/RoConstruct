// =============================================================================
// Face.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Face.cpp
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

#include "../../../../../../tools/rbxgs/Client/App/include/util/Face.h"

namespace RBX
{
void Face::minMax(const G3D::Vector3& point, const G3D::Vector3& normal, float& min, float& max) const
{
	min = 1.0e10;
	max = -1.0e10;
	for (int i = 0; i < 4; ++i)
	{
		const G3D::Vector3& v = (&c0)[i];
		G3D::Vector3 d = v - point;
		float temp = d.x * normal.x;
		temp += d.y * normal.y;
		temp += d.z * normal.z;
		min = G3D::min(min, temp);
		max = G3D::max(max, temp);
	}
}
}
