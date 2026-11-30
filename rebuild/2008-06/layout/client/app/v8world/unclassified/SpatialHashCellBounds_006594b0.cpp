// =============================================================================
// SpatialHashCellBounds_006594b0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/unclassified/SpatialHashCellBounds_006594b0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: free helper next to Inferred_00659460.cpp (cell index of a point at a hash level): 006594b0 (94 B, cdecl,
#include "v8world/SpatialHash2008.h"
#include <G3D/Vector3.h>

namespace RBX
{

struct CellBounds { G3D::Vector3 lo, hi; CellBounds(const G3D::Vector3& l, const G3D::Vector3& h) : lo(l), hi(h) {} };   // INFERRED: six floats at +0..0x14

CellBounds sub_006594b0(int shift, const G3D::Vector3& value)
{
	G3D::Vector3 hiScaled = (value + G3D::Vector3(1.0f, 1.0f, 1.0f)) * (float)(SpatialHash::gridSize << shift);
	G3D::Vector3 loScaled = value * (float)(SpatialHash::gridSize << shift);
	return CellBounds(loScaled, hiScaled);
}

}
