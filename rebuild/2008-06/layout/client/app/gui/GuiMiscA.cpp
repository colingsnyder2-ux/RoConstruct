#include "gui/Gui.h"

namespace RBX {
// removed: dead (OPT:REF), no original identity: UnifiedWidget::render2dChildren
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

