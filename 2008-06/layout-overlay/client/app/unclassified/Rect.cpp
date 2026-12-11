// =============================================================================
// Rect.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Rect.cpp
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

#include "../../../../../../tools/rbxgs/Client/App/include/util/Rect.h"

namespace RBX
{
G3D::Vector2 Rect::positionPoint(Location xLocation, Location yLocation) const
{
	G3D::Vector2 result = (high + low) * 0.5f;
	switch (xLocation)
	{
	case LEFT:
		result.x = low.x;
		break;
	case RIGHT:
		result.x = high.x;
		break;
	}
	switch (yLocation)
	{
	case TOP:
		result.y = low.y;
		return result;
	case BOTTOM:
		result.y = high.y;
		return result;
	case CENTER:
		return result;
	}
	return result;
}
}
