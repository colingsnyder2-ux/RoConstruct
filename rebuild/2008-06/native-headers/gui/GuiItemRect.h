// GuiItemRect.h
// GuiItem::getMyRect, visible to the files that call getMyRect2D as in the shipped client.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "gui/Gui.h"

namespace RBX
{
	// Screen rectangle from the item's position and size.
	__declspec(noinline) inline Rect GuiItem::getMyRect() const
	{
		G3D::Vector2 position = getPosition();
		return Rect(position, position + getSize());
	}
}
