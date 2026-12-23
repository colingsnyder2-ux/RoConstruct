// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "gui/Gui.h"
#include "util/Name.h"
#include "util/object.h"
namespace RBX
{
	GuiItem::GuiItem() : guiSize(0, 0) { setName("Unnamed GuiItem"); }
}

void RBX::GuiItem::onDescendentRemoving(const boost::shared_ptr<Instance>& instance)
{
	if (instance.get() == focus.get())
		loseFocus();
	Instance::onDescendentRemoving(instance);
}

namespace RBX
{
	// INFERRED: unit-local inline definitions (the ScriptFileLoad.cpp getContext pattern). gui/Gui.h declares both out of
	inline GuiItem* GuiItem::getFocus()
	{
		return focus.get();
	}

	inline void UnifiedWidget::setMenuState(MenuState state)
	{
		if (menuState != state)
		{
			menuState = state;
			onMenuStateChanged();
		}
	}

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

	GuiResponse UnifiedWidget::processHover(const GuiEvent& event)
	{
		loseFocus();

		if (getMyRect().pointInRect(event.mousePosition))
		{
			switch (event.eventType)
			{
				case UIEvent::MOUSE_LEFT_BUTTON_DOWN:
				setMenuState(SHOWN_APPEARING);
				break;
				case UIEvent::MOUSE_LEFT_BUTTON_UP:
				setMenuState(SHOWN);
				break;
			}

			return GuiResponse::used();
		}

		setMenuState(NOTHING);
		return GuiResponse::notUsed();
	}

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
}

RBX::GuiResponse RBX::GuiItem::process(const GuiEvent& event)
{
	if ((int)event.eventType >= 1 && event.eventType == UIEvent::MOUSE_IDLE)
		return GuiResponse::notUsed();
	if (focus) {
		if (focus->canLoseFocus()) {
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

const G3D::Color4& RBX::GuiItem::disabledFill() {
	static G3D::Color4 c(0.7f, 0.7f, 0.7f, 0.5f);
	return c;
}

const G3D::Color4& RBX::GuiItem::translucentBackdrop()
{
	static const G3D::Color4 c(0.6f, 0.6f, 0.6f, 0.6f);
	return c;
}

RBX::GuiResponse RBX::GuiItem::processNonFocus(const GuiEvent& event)
{
	for (size_t i = 0; i < numChildren(); ++i) {
		GuiItem* item = dynamic_cast<GuiItem*>(getChild(i));
		if (item && item != focus.get()) {
			GuiResponse response = item->process(event);
			if (response.wasUsed()) {
				loseFocus();
				focus = shared_from(item);
				focus->loseFocus();
				return response;
			}
		}
	}
	return GuiResponse::notUsed();
}
namespace RBX
{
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

	GuiResponse UnifiedWidget::processShown(const GuiEvent& event)
	{
		if (getMyRect().pointInRect(event.mousePosition))
			return processShown_InTitle(event);

		return processShown_OutOfTitle(event);
	}
}

namespace RBX
{
	// Genuine public API, native600f10: attach child to this, release passed owner.
	// Keep observed out-of-line boundary used by all native panel builders.
	void GuiItem::addGuiItem(boost::shared_ptr<GuiItem> item) {
		item->setParent(this);
	}
}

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

namespace RBX
{
UnifiedWidget::UnifiedWidget()
{
	init();
}
}
