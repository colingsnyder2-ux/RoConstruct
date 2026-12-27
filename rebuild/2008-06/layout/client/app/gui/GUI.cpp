// GUI.cpp
// Core GUI widget classes: focus handling, menus, panels, text display and the root canvas.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "gui/Gui.h"

namespace RBX
{
	GuiItem::GuiItem() : guiSize(0, 0)
	{
		setName("Unnamed GuiItem");
	}

	// Drops focus if the focused item is being removed.
	void GuiItem::onDescendentRemoving(const boost::shared_ptr<Instance>& instance)
	{
		if (instance.get() == focus.get())
			loseFocus();
		Instance::onDescendentRemoving(instance);
	}

	inline GuiItem* GuiItem::getFocus()
	{
		return focus.get();
	}

	// Changes the menu state and notifies only when it differs.
	void UnifiedWidget::setMenuState(MenuState state)
	{
		if (menuState != state)
		{
			menuState = state;
			onMenuStateChanged();
		}
	}

	// Handles mouse input over the title of an open menu, closing it back to hover on release.
	GuiResponse UnifiedWidget::processShown_InTitle(const GuiEvent& event)
	{
		loseFocus();

		if (menuState == SHOWN)
		{
			if (event.eventType == UIEvent::MOUSE_LEFT_BUTTON_UP)
				setMenuState(HOVER);
			return GuiResponse::used();
		}
		else
		{
			if (event.eventType == UIEvent::MOUSE_LEFT_BUTTON_UP)
				setMenuState(SHOWN);
			return GuiResponse::used();
		}
	}

	// Opens the menu on click while hovering and reacts to the mouse leaving.
	GuiResponse UnifiedWidget::processHover(const GuiEvent& event)
	{
		loseFocus();

		if (getMyRect().pointInRect(event.mousePosition))
		{
			switch (event.eventType)
			{
			case UIEvent::MOUSE_LEFT_BUTTON_DOWN:
				setMenuState(SHOWN_APPEARING);
				return GuiResponse::used();
			case UIEvent::MOUSE_LEFT_BUTTON_UP:
				setMenuState(SHOWN);
				return GuiResponse::used();
			}

			return GuiResponse::used();
		}

		setMenuState(NOTHING);
		return GuiResponse::notUsed();
	}

	// Opens or highlights an idle widget when the mouse reaches it.
	GuiResponse UnifiedWidget::processNothing(const GuiEvent& event)
	{
		loseFocus();

		if (getMyRect().pointInRect(event.mousePosition))
		{
			switch (event.eventType)
			{
			case UIEvent::MOUSE_LEFT_BUTTON_DOWN:
			case UIEvent::MOUSE_LEFT_BUTTON_UP:
				setMenuState(SHOWN_APPEARING);
				return GuiResponse::used();
			case UIEvent::MOUSE_MOVE:
				setMenuState(HOVER);
				return GuiResponse::used();
			}

			return GuiResponse::notUsed();
		}

		setMenuState(NOTHING);
		return GuiResponse::notUsed();
	}

	// Routes an event to the focused child first, otherwise to the other children.
	GuiResponse GuiItem::process(const GuiEvent& event)
	{
		if ((int)event.eventType >= 1 && event.eventType == UIEvent::MOUSE_IDLE)
			return GuiResponse::notUsed();
		if (focus)
		{
			if (focus->canLoseFocus())
			{
				GuiResponse result = processNonFocus(event);
				if (result.wasUsed())
					return result;
			}
			GuiResponse result = focus->process(event);
			if (result.wasUsed())
				return result;
			loseFocus();
		}
		return processNonFocus(event);
	}

	const G3D::Color4& GuiItem::disabledFill()
	{
		static G3D::Color4 c(0.7f, 0.7f, 0.7f, 0.5f);
		return c;
	}

	const G3D::Color4& GuiItem::translucentBackdrop()
	{
		static const G3D::Color4 c(0.6f, 0.6f, 0.6f, 0.6f);
		return c;
	}

	// Offers the event to unfocused children and moves focus to the one that uses it.
	GuiResponse GuiItem::processNonFocus(const GuiEvent& event)
	{
		for (size_t i = 0; i < numChildren(); ++i)
		{
			GuiItem* item = dynamic_cast<GuiItem*>(getChild(i));
			if (item && item != focus.get())
			{
				GuiResponse response = item->process(event);
				if (response.wasUsed())
				{
					loseFocus();
					focus = shared_from(item);
					focus->loseFocus();
					return response;
				}
			}
		}
		return GuiResponse::notUsed();
	}

	GuiItem* GuiItem::getGuiItem(int index)
	{
		return dynamic_cast<GuiItem*>(getChild(index));
	}

	const GuiItem* GuiItem::getGuiParent() const
	{
		return dynamic_cast<const GuiItem*>(getParent());
	}

	const G3D::Color4& GuiItem::menuEnabledFill()
	{
		static G3D::Color4 c(0.3f, 0.3f, 0.3f, 1.0f);
		return c;
	}

	const G3D::Color4& GuiItem::menuDisabledFill()
	{
		static G3D::Color4 c(0.6f, 0.6f, 0.6f, 1.0f);
		return c;
	}

	// Handles mouse input outside the title of an open menu, forwarding it to the menu items.
	GuiResponse UnifiedWidget::processShown_OutOfTitle(const GuiEvent& event)
	{
		UnifiedWidget* oldFocus = dynamic_cast<UnifiedWidget*>(getFocus());

		switch (event.eventType)
		{
		case UIEvent::MOUSE_LEFT_BUTTON_DOWN:
		case UIEvent::MOUSE_LEFT_BUTTON_UP:
		{
			GuiResponse response = GuiItem::process(event);
			if (response.wasNotUsed() || response.wasFinished())
			{
				if (response.wasFinished())
					loseFocus();
				setMenuState(NOTHING);
			}
			return response;
		}
		case UIEvent::MOUSE_MOVE:
		{
			MenuState oldFocusMenuState = oldFocus ? oldFocus->menuState : NOTHING;
			GuiItem::process(event);
			if (oldFocus)
			{
				UnifiedWidget* newFocus = dynamic_cast<UnifiedWidget*>(getFocus());
				if (newFocus && newFocus != oldFocus)
					newFocus->setMenuState(oldFocusMenuState);
			}
			return GuiResponse::used();
		}
		}

		return GuiResponse::notUsed();
	}

	// Picks in-title or out-of-title handling for an open menu from the mouse position.
	GuiResponse UnifiedWidget::processShown(const GuiEvent& event)
	{
		if (getMyRect().pointInRect(event.mousePosition))
			return processShown_InTitle(event);

		return processShown_OutOfTitle(event);
	}

	// Sets horizontal layout, clear backdrop and visible.
	void TopMenuBar::init()
	{
		layoutStyle = Layout::HORIZONTAL;
		backdropColor = G3D::Color4::clear();
		visible = true;
	}

	// Sums or maxes child sizes according to the layout direction.
	G3D::Vector2 TopMenuBar::getSize() const
	{
		G3D::Vector2 result(0.0f, 0.0f);
		for (size_t i = 0; i < numChildren(); ++i)
		{
			const GuiItem* item = dynamic_cast<const GuiItem*>(getChild(i));
			if (item)
			{
				G3D::Vector2 size = item->getSize();
				switch (layoutStyle)
				{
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

	// Returns where a child sits by stacking the sizes of the children before it.
	G3D::Vector2 TopMenuBar::getChildPosition(const GuiItem* child) const
	{
		G3D::Vector2 position = getPosition();
		G3D::Vector2 size = getSize();
		for (size_t i = 0; i < numChildren(); ++i)
		{
			const GuiItem* item = dynamic_cast<const GuiItem*>(getChild(i));
			if (item)
			{
				G3D::Vector2 childSize = item->getSize();
				if (item == child)
				{
					int crossAxis = (layoutStyle + 1) % 2;
					position[crossAxis] += (size[crossAxis] - childSize[crossAxis]) * 0.5f;
					return position;
				}
				switch (layoutStyle)
				{
				case Layout::HORIZONTAL:
				case Layout::VERTICAL:
					position[layoutStyle] += item->getSize()[layoutStyle];
					break;
				}
			}
		}
		return position;
	}

	// Gives children the event and swallows mouse events over an opaque backdrop.
	GuiResponse TopMenuBar::process(const GuiEvent& event)
	{
		if (isVisible())
		{
			{
				GuiResponse response = GuiItem::process(event);
				if (response.wasUsed())
					return response;
			}
			if (backdropColor.a > 0.0f && event.eventType >= UIEvent::MOUSE_RIGHT_BUTTON_DOWN &&
			    event.eventType <= UIEvent::MOUSE_IDLE && getMyRect().pointInRect(event.mousePosition))
				return GuiResponse::used();
		}
		return GuiResponse::notUsed();
	}

	G3D::Vector2 GuiRoot::canvasSize;

	void GuiRoot::render2dItem(Adorn* adorn, GuiItem* item)
	{
		setCanvasSize(G3D::Vector2(G3D::Vector2int16(adorn->getWidth(), adorn->getHeight())));
		item->render2d(adorn);
	}

	// Names the panel and copies layout, backdrop, alignment and offset settings.
	void RelativePanel::init(const Layout& layout)
	{
		setName("RelativePanel");
		layoutStyle = layout.layoutStyle;
		backdropColor = layout.backdropColor;
		xLocation = layout.xLocation;
		yLocation = layout.yLocation;
		offset = layout.offset;
	}

	// Positions the panel on the canvas by its alignment and inset offset.
	G3D::Vector2 RelativePanel::getPosition() const
	{
		Rect canvas(GuiRoot::getCanvasSize());
		Rect me(getSize());
		canvas = canvas.inset(offset);
		return canvas.positionChild(me, xLocation, yLocation).low;
	}

	// 00600f90
	RelativePanel::RelativePanel(const Layout& layout)
	{
		init(layout);
	}

	// Positions the panel at a percentage point of the canvas.
	G3D::Vector2 PercentPanel::getPosition() const
	{
		Rect canvas(GuiRoot::getCanvasSize());
		G3D::Vector2 pixelPosition = GuiRoot::toPixelSize(position);
		return canvas.positionPoint(pixelPosition, xLocation, yLocation);
	}

	PercentPanel::PercentPanel(Rect::Location xLoc, Rect::Location yLoc, const G3D::Vector2 pos)
	    : TopMenuBar(),
	      xLocation(xLoc),
	      yLocation(yLoc),
	      position(pos)
	{
	}

	int TextDisplay::getFontSize() const
	{
		return fontSize;
	}

	std::string TextDisplay::getLabel() const
	{
		return label;
	}

	void TextDisplay::render2d(Adorn* adorn)
	{
		label2d(adorn, getLabel(), fontColor, borderColor, align);
	}

	// Sets default size, font, colours and left alignment.
	void TextDisplay::init()
	{
		setGuiSize(G3D::Vector2(180.0f, 30.0f));
		fontSize = 18;
		fontColor = G3D::Color3::purple();
		borderColor = G3D::Color4::zero();
		align = Adorn::XALIGN_LEFT;
	}

	// Creates a named text label with default styling.
	TextDisplay::TextDisplay(const std::string& name, const std::string& text)
	{
		init();
		setName(name);
		label = text;
	}

	GuiRoot::GuiRoot() : GuiItem()
	{
		setName("GuiRoot");
	}

	// Converts percentage coordinates to pixels, keeping a 4:3 region of the canvas.
	G3D::Vector2 GuiRoot::toPixelSize(const G3D::Vector2& percent)
	{
		G3D::Vector2 pixelSize(0, 0);
		if (canvasSize.y > 0.75f * canvasSize.x)
			pixelSize = (0.01f * percent) * G3D::Vector2(canvasSize.x, 0.75f * canvasSize.x);
		else
			pixelSize = (0.01f * percent) * G3D::Vector2(1.33f * canvasSize.y, canvasSize.y);
		return pixelSize;
	}

	// Records the canvas size and draws every GUI child.
	void GuiRoot::render2d(Adorn* adorn)
	{
		setCanvasSize(G3D::Vector2(G3D::Vector2int16(adorn->getWidth(), adorn->getHeight())));

		for (unsigned int i = 0; i < numChildren(); ++i)
		{
			Instance* instance = getChild(i); // native Instance.h: (*children)[i].get()
			GuiItem* item = dynamic_cast<GuiItem*>(instance);

			if (item != NULL)
				item->render2d(adorn);
		}
	}

	bool GuiRoot::askSetParent(const Instance*) const
	{
		return true;
	}

	int GuiRoot::normalizedFontSize(int fontSize)
	{
		static G3D::Vector2 percentSize(100.0f, 75.0f);
		return G3D::iRound(floorf(fontSize * toPixelSize(percentSize).x * 0.001f));
	}

	// 00573250: (0.7, 0.7, 0.7, 1) from 008288b8 and fld1.
	const G3D::Color4& GuiItem::menuSelect()
	{
		static G3D::Color4 c(0.7f, 0.7f, 0.7f, 1.0f);
		return c;
	}

	// 00573310
	Rect GuiItem::getMyRect() const
	{
		G3D::Vector2 position = getPosition();
		return Rect(position, position + getSize());
	}

	// Draws a text label with fill and border colours, placed inside the item's rect by horizontal align.
	// 00573360
	void GuiItem::label2d(Adorn* adorn, const std::string& label, const G3D::Color4& fill, const G3D::Color4& border,
	    Adorn::XAlign align) const
	{
		if (label.size() == 0)
			return;

		Rect myRect = getMyRect();

		G3D::Vector2 size = myRect.size();
		G3D::Vector2 pos = myRect.center();

		switch (align)
		{
		case Adorn::XALIGN_LEFT:
		default:
			pos.x = myRect.low.x + size.x * 0.1f;
			break;

		case Adorn::XALIGN_RIGHT:
			pos.x = myRect.high.x - size.x * 0.1f;
			break;

		case Adorn::XALIGN_CENTER:
			break;
		}

		adorn->drawFont2D(
		    label, pos, getFontSize(), fill, border, align, Adorn::YALIGN_CENTER, Adorn::PROPORTIONAL_SPACING);
	}

	void GuiItem::addGuiItem(boost::shared_ptr<GuiItem> item)
	{
		item->setParent(this);
	}

	// 005735a0: (0, 28.0f 0082f864).
	G3D::Vector2 UnifiedWidget::childOffset() const
	{
		return G3D::Vector2(0.0f, 28.0f);
	}

	// Draws the bar's backdrop, if it has one, then its GUI children, only while visible.
	// 00574050
	void TopMenuBar::render2d(Adorn* adorn)
	{
		if (isVisible())
		{
			if (backdropColor != G3D::Color4::clear())
				adorn->rect2d(getMyRect2D(), backdropColor);

			for (size_t i = 0; i < numChildren(); i++)
			{
				GuiItem* current = dynamic_cast<GuiItem*>(getChild(i));
				if (current)
					current->render2d(adorn);
			}
		}
	}

	// Sets up a named menu bar with the given layout, giving it a grey backdrop if translucent.
	// 00573cb0
	TopMenuBar::TopMenuBar(const std::string& name, Layout::Style style, bool translucent)
	{
		layoutStyle = Layout::HORIZONTAL;
		backdropColor = G3D::Color4::clear();
		visible = true;
		setName(name);
		layoutStyle = style;
		if (translucent)
		{
			// INFERRED: guarded local static (guard 00974e50 bit 0, storage 00974e40); the same 0.6f grey as GuiItem::translucentBackdrop() may be what the original inlined here.
			static G3D::Color4 c(0.6f, 0.6f, 0.6f, 0.6f);
			backdropColor = c;
		}
	}

	// 00574170: adorn->rect2d (slot 11) / outlineRect2d (slot 10) of the out-of-line getMyRect2D 00573960, then
	// label2d 00573360 with Color3::black, Color4::clear (007baf10) and XAlign 2.
	void UnifiedWidget::render2dMe(Adorn* adorn)
	{
		adorn->rect2d(getMyRect2D(), menuState != NOTHING ? menuSelect() : G3D::Color4(G3D::Color3::white()));
		adorn->outlineRect2d(getMyRect2D(), 1.0f, G3D::Color3::black());
		label2d(adorn, getName(), G3D::Color3::black(), G3D::Color4::clear(), Adorn::XALIGN_CENTER);
	}

	// Draws child items when the widget's state shows them.
	void UnifiedWidget::render2dChildren(Adorn* adorn)
	{
		if (showChildren())
		{
			for (size_t i = 0; i < numChildren(); ++i)
			{
				GuiItem* item = dynamic_cast<GuiItem*>(getChild(i));
				if (item)
					item->render2d(adorn);
			}
		}
	}

	// 00574300: isVisible (slot 21), render2dMe (slot 28), render2dChildren 00574280.
	void UnifiedWidget::render2d(Adorn* adorn)
	{
		if (isVisible())
		{
			render2dMe(adorn);
			render2dChildren(adorn);
		}
	}

	// 00574330: canvas height GuiRoot::canvasSize.y (00974d7c), rows of size.y + 4 between 20 and canvas - 120.
	G3D::Vector2 UnifiedWidget::firstChildPosition() const
	{
		G3D::Vector2 position = getPosition();
		G3D::Vector2 size = getSize();
		position.x = (size.x + 4.0f) + position.x;
		int rowHeight = int(size.y) + 4;
		int maxRows = (int(GuiRoot::getCanvasSize().y) - 120) / rowHeight;
		int row = (int(position.y) - 20) / rowHeight;
		int half = int(numChildren()) / 2;
		maxRows -= half;
		row = std::max(half, row);
		row = std::min(maxRows, row);
		position.y = float((row - half) * rowHeight + 20);
		return position;
	}

	// 00574400: firstChildPosition (slot 26), then childOffset (slot 27) per GuiItem child before `child`.
	G3D::Vector2 UnifiedWidget::getChildPosition(const GuiItem* child) const
	{
		G3D::Vector2 position = firstChildPosition();
		for (size_t i = 0; i < numChildren(); ++i)
		{
			const GuiItem* item = dynamic_cast<const GuiItem*>(getChild(i));
			if (item)
			{
				if (item == child)
					return position;
				position += childOffset();
			}
		}
		return position;
	}

	// 005cf4e0 (folded with Widget::onLoseFocus).
	bool UnifiedWidget::canLoseFocus()
	{
		return true;
	}

	int UnifiedWidget::getFontSize() const
	{
		return 10;
	}

	void UnifiedWidget::onMenuStateChanged() {}

	void UnifiedWidget::onLoseFocus()
	{
		menuState = NOTHING;
	}

	void UnifiedWidget::init()
	{
		setGuiSize(G3D::Vector2(140.0f, 24.0f));
		menuState = NOTHING;
	}

	// Dispatches mouse events to the handler for the current menu state.
	GuiResponse UnifiedWidget::process(const GuiEvent& event)
	{
		if (isVisible() && event.eventType >= UIEvent::MOUSE_RIGHT_BUTTON_DOWN &&
		    event.eventType <= UIEvent::MOUSE_IDLE)
		{
			switch (menuState)
			{
			case NOTHING:
				return processNothing(event);
			case HOVER:
				return processHover(event);
			case SHOWN_APPEARING:
			case SHOWN:
				return processShown(event);
			default:
				return GuiResponse::notUsed();
			}
		}
		else
		{
			return GuiResponse::notUsed();
		}
	}
}
