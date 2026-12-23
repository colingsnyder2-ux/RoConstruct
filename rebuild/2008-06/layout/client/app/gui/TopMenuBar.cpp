// =============================================================================
// TopMenuBar.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/gui/TopMenuBar.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "gui/Gui.h"
#include "util/object.h"

namespace RBX
{
void TopMenuBar::init()
{
	layoutStyle = Layout::HORIZONTAL;
	backdropColor = G3D::Color4::clear();
	visible = true;
}
}

namespace RBX
{
G3D::Vector2 TopMenuBar::getSize() const
{
	G3D::Vector2 result(0.0f, 0.0f);
	for (size_t i = 0; i < numChildren(); ++i) {
		const GuiItem* item = dynamic_cast<const GuiItem*>(getChild(i));
		if (item) {
			G3D::Vector2 size = item->getSize();
			switch (layoutStyle) {
			case Layout::HORIZONTAL:
				result.x += size.x;
				result.y = G3D::max(result.y, size.y);
				break;
			case Layout::VERTICAL:
				result.x = G3D::max(result.x, size.x);
				result.y += size.y;
				break;
			}
		}
	}
	return result;
}
}

namespace RBX
{
G3D::Vector2 TopMenuBar::getChildPosition(const GuiItem* child) const
{
	G3D::Vector2 position = getPosition();
	G3D::Vector2 size = getSize();
	for (size_t i = 0; i < numChildren(); ++i) {
		const GuiItem* item = dynamic_cast<const GuiItem*>(getChild(i));
		if (item) {
			G3D::Vector2 childSize = item->getSize();
			if (item == child) {
				int crossAxis = (layoutStyle + 1) % 2;
				position[crossAxis] += (size[crossAxis] - childSize[crossAxis]) * 0.5f;
				return position;
			}
			switch (layoutStyle) {
			case Layout::HORIZONTAL:
			case Layout::VERTICAL:
				position[layoutStyle] += item->getSize()[layoutStyle];
				break;
			}
		}
	}
	return position;
}
}

namespace RBX
{
GuiResponse TopMenuBar::process(const GuiEvent& event)
{
	if (isVisible()) {
		{
			GuiResponse response = GuiItem::process(event);
			if (response.wasUsed())
				return response;
		}
		if (backdropColor.a > 0.0f && event.eventType >= UIEvent::MOUSE_RIGHT_BUTTON_DOWN
			&& event.eventType <= UIEvent::MOUSE_IDLE && getMyRect().pointInRect(event.mousePosition))
			return GuiResponse::used();
	}
	return GuiResponse::notUsed();
}
}
