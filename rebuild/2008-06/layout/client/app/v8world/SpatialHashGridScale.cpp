// =============================================================================
// SpatialHashGridScale.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/SpatialHashGridScale.cpp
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

// (gridSize << level cells per unit): returns the pair ((v + 1) * s, v * s). INFERRED name.
#include "v8world/SpatialHash2008.h"
#include <G3D/Vector3.h>
#include <utility>

namespace RBX
{
	std::pair<G3D::Vector3, G3D::Vector3> __cdecl sub_006594b0(int level, const G3D::Vector3& v)
	{
		G3D::Vector3 high = v + G3D::Vector3(1, 1, 1);
		float s = (float)(SpatialHash::gridSize << level);
		return std::make_pair(high * s, v * s);
	}
}
