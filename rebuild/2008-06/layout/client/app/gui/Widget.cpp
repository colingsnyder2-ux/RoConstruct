// Widget.cpp
// Base GUI widget: mouse event routing and hover/pressed drawing.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/variants/widget-rect-2008
#include "gui/Widget.h"

namespace RBX
{
	GuiResponse Widget::processMouse(const GuiEvent& event)
	{
		bool inWidget = getMyRect().pointInRect(event.mousePosition);

		switch (widgetState)
		{
			case NOTHING:
			case HOVER:
				if (inWidget)
				{
					if (!isEnabled())
					{
						widgetState = NOTHING;
						return GuiResponse::used();
					}

					switch (event.eventType)
					{
						case GuiEvent::MOUSE_LEFT_BUTTON_DOWN:
							widgetState = DOWN_OVER;
							onDown(event);
							return GuiResponse::used();

						case GuiEvent::MOUSE_MOVE:
							widgetState = HOVER;
							return GuiResponse::used();

						default:
							return GuiResponse::used();
					}
				}
				else
				{
					widgetState = NOTHING;
					return GuiResponse::notUsed();
				}

			case DOWN_OVER:
				switch (event.eventType)
				{
					case GuiEvent::MOUSE_LEFT_BUTTON_DOWN:
						return GuiResponse::used();

					case GuiEvent::MOUSE_LEFT_BUTTON_UP:
						widgetState = NOTHING;
						onUp(event);

						if (inWidget)
						{
							onClick(event);
							return GuiResponse::finished();
						}
						else
						{
							return GuiResponse::notUsed();
						}

					case GuiEvent::MOUSE_MOVE:
						if (!inWidget)
							widgetState = onDrag(event) ? NOTHING : DOWN_AWAY;

						return GuiResponse::used();
				}
				break;

			case DOWN_AWAY:
				switch (event.eventType)
				{
					case GuiEvent::MOUSE_LEFT_BUTTON_DOWN:
						return GuiResponse::used();

					case GuiEvent::MOUSE_LEFT_BUTTON_UP:
						widgetState = NOTHING;
						onUp(event);

						if (inWidget)
						{
							onClick(event);
							return GuiResponse::used();
						}
						else
						{
							return GuiResponse::notUsed();
						}

					case GuiEvent::MOUSE_MOVE:
						widgetState = inWidget ? DOWN_OVER : DOWN_AWAY;
						return GuiResponse::used();
				}
		}
		return GuiResponse::notUsed();
	}

	// Ignores events while disabled and hands mouse events to the mouse handler.
	GuiResponse Widget::process(const GuiEvent& event)
	{
		if (!isEnabled())
			return GuiResponse::notUsed();
		if (event.eventType >= UIEvent::MOUSE_RIGHT_BUTTON_DOWN && event.eventType <= UIEvent::MOUSE_IDLE)
			return processMouse(event);
		return GuiResponse::notUsed();
	}

	void VerbWidget::onClick(const GuiEvent& event)
	{
		if (verb && verb->isEnabled())
			verb->doIt(event.iDataState);
	}

	Widget::Widget() : widgetState(Widget::NOTHING)
	{
		setGuiSize(G3D::Vector2(100.0f, 24.0f));
	}

	VerbWidget::VerbWidget(Verb* verb) : verb(verb) {}

	bool VerbWidget::isEnabled()
	{
		return Widget::isEnabled() && verb && verb->isEnabled();
	}

	VerbWidget::~VerbWidget() {}

	// Draws the widget rectangle, colored by its hover or pressed state.
	void Widget::render2d(Adorn* adorn)
	{
		if (isVisible())
		{
			if (widgetState == Widget::HOVER || widgetState == Widget::DOWN_AWAY)
			{
				adorn->rect2d(getMyRect2D(), G3D::Color3::gray());
			}
			else if (widgetState == Widget::DOWN_OVER)
			{
				adorn->rect2d(getMyRect2D(), G3D::Color3::yellow());
			}

			label2d(adorn, getTitle(), isEnabled() ? getFontColor() : disabledFill(),
			    G3D::Color4(0.5f, 0.5f, 0.5f, 0.25f), Adorn::XALIGN_LEFT);
		}
	}
}
