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
			GuiResponse response = GuiItem::process(event);
			if (response.wasUsed())
				return response;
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

	// Positions the panel at a percentage point of the canvas.
	G3D::Vector2 PercentPanel::getPosition() const
	{
		Rect canvas(GuiRoot::getCanvasSize());
		G3D::Vector2 pixelPosition = GuiRoot::toPixelSize(position);
		return canvas.positionPoint(pixelPosition, xLocation, yLocation);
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
			Instance* instance = getChild(i);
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

	const G3D::Color4& GuiItem::menuSelect()
	{
		static G3D::Color4 c(0.7f, 0.7f, 0.7f, 1.0f);
		return c;
	}

	Rect GuiItem::getMyRect() const
	{
		G3D::Vector2 position = getPosition();
		return Rect(position, position + getSize());
	}

	// Draws a text label with fill and border colours, placed inside the item's rect by horizontal align.
	void GuiItem::label2d(Adorn* adorn, const std::string& label, const G3D::Color4& fill, const G3D::Color4& border,
	    Adorn::XAlign align) const
	{
		if (label.empty())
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

	G3D::Vector2 UnifiedWidget::childOffset() const
	{
		return G3D::Vector2(0.0f, 28.0f);
	}

	// Draws the bar's backdrop, if it has one, then its GUI children, only while visible.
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
	TopMenuBar::TopMenuBar(const std::string& name, Layout::Style style, bool translucent)
	{
		layoutStyle = Layout::HORIZONTAL;
		backdropColor = G3D::Color4::clear();
		visible = true;
		setName(name);
		layoutStyle = style;
		if (translucent)
		{
			backdropColor = translucentBackdrop();
		}
	}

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

	void UnifiedWidget::render2d(Adorn* adorn)
	{
		if (isVisible())
		{
			render2dMe(adorn);
			render2dChildren(adorn);
		}
	}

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

	// firstChildPosition (slot 26), then childOffset (slot 27) per GuiItem child before `child`.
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

#include "gui/GuiDraw.h"
#include "AppDraw/Textures.h"

namespace RBX
{
	extern ContentProvider* guiContentProvider;

	// Returns a texture proxy for the content id, or null without error if the content is not available.
	static G3D::ReferenceCountedPointer<TextureProxyBase> silentGetTextureProxyBase(Adorn* adorn, const ContentId& id)
	{
		if (guiContentProvider->hasContent(id))
			return Textures::getTextureProxy(adorn, id);
		else
			return NULL;
	}

	// Returns the image size, reading it from the normal texture the first time it is available.
	G3D::Vector2 GuiDrawImage::getImageSize() const
	{
		if (size.isZero() && normal.notNull())
		{
			G3D::Vector2 imageSize = normal->getSize();
			const_cast<GuiDrawImage*>(this)->size = imageSize;
		}

		return size;
	}

	void GuiDrawImage::setImageFromName(Adorn* adorn, const std::string& name)
	{
		ContentId id = ContentId::fromAssets("Textures\\" + name + ".png");
		setImage(adorn, id);
	}

	// Draws the given texture in the rect, falling back to the normal image with overlay colours.
	void GuiDrawImage::draw(Adorn* adorn, G3D::ReferenceCountedPointer<TextureProxyBase> texture, const Rect& rect,
	    const G3D::Color4& behind, const G3D::Color4& inFront)
	{
		G3D::Rect2D rect2D = rect.toRect2D();

		if (texture.notNull())
		{
			adorn->setTexture(0, texture);
			adorn->rect2d(rect2D, G3D::Color4(1.0f, 1.0f, 1.0f, 1.0f));
			adorn->setTexture(0, NULL);
		}
		else if (normal.notNull())
		{
			adorn->rect2d(rect2D, behind);
			draw(adorn, normal, rect, G3D::Color4::clear(), G3D::Color4::clear());
			adorn->rect2d(rect2D, inFront);
		}
	}

	// Picks the texture and tint that match the enabled flag and widget state, then draws it.
	void GuiDrawImage::render2d(Adorn* adorn, bool enabled, Rect& rect, Widget::WidgetState state)
	{
		if (!enabled)
		{
			draw(adorn, disable, rect, G3D::Color4::clear(), G3D::Color4(1.0f, 1.0f, 1.0f, 0.5f));
		}
		else if (state == Widget::NOTHING)
		{
			draw(adorn, normal, rect, G3D::Color4::clear(), G3D::Color4::clear());
		}
		else if (state != Widget::HOVER && state != Widget::DOWN_AWAY)
		{
			draw(adorn, down, rect, G3D::Color3::blue(), G3D::Color4::clear());
		}
		else
		{
			draw(adorn, hover, rect, G3D::Color3::yellow(), G3D::Color4::clear());
		}
	}

	// Switches to a new texture id and reloads all state images and the cached size.
	bool GuiDrawImage::setImage(Adorn* adorn, const TextureId& textureId)
	{
		if (textureId != currentTexture)
		{
			currentTexture = textureId;

			normal = NULL;
			hover = NULL;
			down = NULL;
			disable = NULL;

			size = G3D::Vector2(0.0f, 0.0f);

			normal = silentGetTextureProxyBase(adorn, currentTexture);

			if (normal.notNull())
			{
				std::string id = textureId.toString();
				std::string base = id.substr(0, id.size() - 4);

				hover = silentGetTextureProxyBase(adorn, ContentId(base + "_ovr.png"));
				down = silentGetTextureProxyBase(adorn, ContentId(base + "_dn.png"));
				disable = silentGetTextureProxyBase(adorn, ContentId(base + "_ds.png"));
			}
		}

		return normal.notNull();
	}
}
