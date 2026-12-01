// =============================================================================
// BackpackItemRender.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/BackpackItemRender.cpp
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

#include "v8datamodel/Hopper.h"
#include "v8datamodel/Workspace.h"
#include "util/Utilities.h"

namespace RBX
{
#ifdef NATIVE_BACKPACK_ITEM_PENDING
	void BackpackItem::render2d(Adorn* adorn)
	{
		bool imageServerViewHack = false;
		Workspace* workspace = ServiceProvider::find<Workspace>(this);
		if (workspace && workspace->imageServerViewHack)
			imageServerViewHack = true;
		Rect rect = imageServerViewHack ? Rect(GuiRoot::getCanvasSize()) : getMyRect();

		int fontSize = GuiRoot::normalizedFontSize(12);
		float side = rect.size().x * 0.2f;
		Rect numberRect = Rect::fromLowSize(G3D::Vector2(rect.low.x + 2.0f, rect.high.y - 2.0f - side), G3D::Vector2(side, side));

		if (!imageServerViewHack)
			adorn->rect2d(rect.toRect2D(), translucentBackdrop());

		if (isEnabled())
		{
			adorn->rect2d(numberRect.toRect2D(), G3D::Color3::gray());
			G3D::Color4 fontColor(G3D::Color3::white());
			int number = getParent()->findChildIndex(this) + 1;
			adorn->drawFont2D(StringConverter<int>::convertToString(number), numberRect.center(), fontSize, fontColor,
							  G3D::Color4::clear(), Adorn::XALIGN_CENTER, Adorn::YALIGN_CENTER, Adorn::PROPORTIONAL_SPACING);
		}

		if (drawSelected())
			adorn->outlineRect2d(rect.toRect2D(), 3.0f, G3D::Color3::green());

		if (guiImageDraw.setImage(adorn, textureId))
		{
			Rect imageRect(rect.low.x + fontSize, rect.low.y + fontSize, rect.high.x - fontSize, rect.high.y - fontSize);
			guiImageDraw.render2d(adorn, isEnabled() || imageServerViewHack, imageRect, widgetState);
		}
		else
		{
			Widget::render2d(adorn);
		}
	}
#endif
}
