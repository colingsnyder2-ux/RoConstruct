// =============================================================================
// GUI__OgreAuto_RBX_UnifiedWidget.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/gui/GUI__OgreAuto_RBX_UnifiedWidget.cpp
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

#include "gui/Gui.h"

namespace RBX
{
void UnifiedWidget::render2dMe(Adorn* adorn)
{
	{
		G3D::Color4 temporary;
		const G3D::Color4* color;
		if (menuState) {
			static G3D::Color4 selectedColor(0.7f, 0.7f, 0.7f, 1.0f);
			color = &selectedColor;
		} else {
			const G3D::Color3& v = G3D::Color3::white();
			temporary.r = v.r;
			temporary.g = v.g;
			temporary.b = v.b;
			temporary.a = 1.0f;
			color = &temporary;
		}
		adorn->rect2d((this->*(&UnifiedWidget::getMyRect2D))(), *color);
	}
	adorn->outlineRect2d((this->*(&UnifiedWidget::getMyRect2D))(), 1.0f, G3D::Color4(G3D::Color3::black(), 1.0f));
	label2d(adorn, getName(), G3D::Color4(G3D::Color3::black(), 1.0f), G3D::Color4::zero(), Adorn::XALIGN_CENTER);
}
}

namespace RBX
{
void UnifiedWidget::setMenuState(MenuState value)
{
	if (menuState != value) {
		menuState = value;
		onMenuStateChanged();
	}
}
}

namespace RBX
{
void UnifiedWidget::render2dChildren(Adorn* adorn)
{
	if (menuState >= SHOWN_APPEARING) {
		for (unsigned int i = 0; i < numChildren(); ++i) {
			GuiItem* item = dynamic_cast<GuiItem*>(getChild(i));
			if (item)
				item->render2d(adorn);
		}
	}
}
}
