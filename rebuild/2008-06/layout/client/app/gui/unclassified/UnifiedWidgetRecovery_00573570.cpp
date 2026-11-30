// =============================================================================
// UnifiedWidgetRecovery_00573570.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/gui/unclassified/UnifiedWidgetRecovery_00573570.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "gui/Gui.h"
namespace RBX
{
	void UnifiedWidget::init()
	{
		setGuiSize(G3D::Vector2(140.0f, 24.0f));
		menuState = NOTHING;
	}

	void UnifiedWidget::render2dChildren(Adorn* adorn)
	{
		if (menuState >= SHOWN_APPEARING)
		{
			for (size_t i = 0; i < numChildren(); ++i)
			{
				if (GuiItem* guiItem = dynamic_cast<GuiItem*>(getChild(i)))
					guiItem->render2d(adorn);
			}
		}
	}

	GuiResponse UnifiedWidget::processShown_OutOfTitle(const GuiEvent& event)
	{
		UnifiedWidget* oldFocus = dynamic_cast<UnifiedWidget*>(getFocus());

		if (event.eventType >= GuiEvent::MOUSE_LEFT_BUTTON_DOWN)
		{
			if (event.eventType > GuiEvent::MOUSE_LEFT_BUTTON_UP)
			{
				if (event.eventType == GuiEvent::MOUSE_MOVE)
				{
					MenuState oldFocusMenuState = oldFocus ? oldFocus->menuState : NOTHING;
					GuiResponse response = GuiItem::process(event);

					if (oldFocus)
					{
						if (UnifiedWidget* newFocus = dynamic_cast<UnifiedWidget*>(getFocus()))
						{
							if (newFocus != oldFocus)
								newFocus->setMenuState(oldFocusMenuState);
						}
					}

					return GuiResponse::used();
				}
			}
			else
			{
				GuiResponse response = GuiItem::process(event);

				if (response.wasNotUsed())
				{
					RBXASSERT(!getFocus());
					setMenuState(NOTHING);
				}
				else if (response.wasFinished())
				{
					loseFocus();
					setMenuState(NOTHING);
				}

				return response;
			}
		}

		RBXASSERT(false);
		return GuiResponse::notUsed();
	}
}
