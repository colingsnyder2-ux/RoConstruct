// =============================================================================
// Rect.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/Rect.cpp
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

// 2008-06 native RBX::Rect positioning bodies (inactive): the original util/Rect.cpp unit 005cef00..005cf000, apart
// from the GUI.cpp panels (00573480..00574130) that call them. Moved out of GuiPanels.cpp (batch 36) so the panel
// callers no longer see these bodies (flags copied from GuiPanels.cpp).
#include "util/Rect.h"
#include <algorithm>

namespace RBX
{
	// 005ceea0 (registry func_005ceea0; caller HealthHud::render2d 006568e8). Statement shape from the 2007
	// openrbx Client/App/util/Rect.cpp positionPoint(Location, Location): center, then the two switches; the
	// y switch's `case CENTER: return point;` is the dead `sub edx, 3` compare before the shared ret (005ceee5).
	// Retires the donor-header copy in OgreAuto_RBX_Rect.cpp (no /Ob2 /Oy /GF flags, rbxgs util/Rect.h).
	G3D::Vector2 Rect::positionPoint(Location xLocation, Location yLocation) const
	{
		G3D::Vector2 point = center();

		switch (xLocation)
		{
		case LEFT:
			point.x = low.x;
			break;
		case RIGHT:
			point.x = high.x;
			break;
		}

		switch (yLocation)
		{
		case TOP:
			point.y = low.y;
			break;
		case BOTTOM:
			point.y = high.y;
			break;
		case CENTER:
			return point;
		}

		return point;
	}

	// 005cef00
	G3D::Vector2 Rect::positionPoint(const G3D::Vector2& point, Location xLocation, Location yLocation) const
	{
		G3D::Vector2 answer;

		switch (xLocation)
		{
		case LEFT:
			answer.x = point.x + low.x;
			break;
		case RIGHT:
			answer.x = high.x - point.x;
			break;
		}

		switch (yLocation)
		{
		case TOP:
			answer.y = point.y + low.y;
			break;
		case BOTTOM:
			answer.y = high.y - point.y;
			break;
		}

		return answer;
	}

	// 005cef60
	Rect Rect::positionChild(const RBX::Rect& child, Location xLocation, Location yLocation) const
	{
		G3D::Vector2 newLow;
		G3D::Vector2 childSize = child.size();

		switch (xLocation)
		{
		case LEFT:
			newLow.x = low.x;
			break;
		case RIGHT:
			newLow.x = high.x - childSize.x;
			break;
		case CENTER:
			newLow.x = (high.x - childSize.x) * 0.5f;
			break;
		}

		switch (yLocation)
		{
		case TOP:
			newLow.y = low.y;
			break;
		case BOTTOM:
			newLow.y = high.y - childSize.y;
			break;
		case CENTER:
			newLow.y = (high.y - childSize.y) * 0.5f;
			break;
		}

		return fromLowSize(newLow, childSize);
	}

	// 005cf000 (registry func_005cf000; caller 0046a010). openrbx Client/App/util/Rect.cpp unionWith(const Rect&):
	// std::min/std::max select by reference (the target picks a pointer, then loads it).
	void Rect::unionWith(const Rect& other)
	{
		low.x = std::min(low.x, other.low.x);
		low.y = std::min(low.y, other.low.y);
		high.x = std::max(high.x, other.high.x);
		high.y = std::max(high.y, other.high.y);
	}
}

#include "../../../../../../tools/rbxgs/Client/App/include/util/Rect.h"

