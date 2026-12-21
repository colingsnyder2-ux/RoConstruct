// =============================================================================
// GuiItem.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/gui/GuiItem.cpp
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
#include "util/Name.h"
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

	// dedup: GuiItem::getMyRect defined in GUI_UnifiedWidgetLayout_exact.obj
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

	// dedup: RBX::GuiItem::menuSelect defined in GUI_UnifiedWidgetLayout_exact.obj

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

#ifdef UNIFIEDWIDGET_OUTOFTITLE_IN_GUI_UNIT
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
				MenuState state = oldFocus != NULL ? oldFocus->getMenuState() : NOTHING;

				GuiItem::process(event);

				if (oldFocus != NULL)
				{
					UnifiedWidget* newFocus = dynamic_cast<UnifiedWidget*>(getFocus());

					if (newFocus != NULL && newFocus != oldFocus)
						newFocus->setMenuState(state);
				}

				return GuiResponse::used();
			}
		}

		return GuiResponse::notUsed();
	}
#endif

	GuiResponse UnifiedWidget::processShown(const GuiEvent& event)
	{
		if (getMyRect().pointInRect(event.mousePosition))
			return processShown_InTitle(event);

		return processShown_OutOfTitle(event);
	}
}

// ---- merged from GuiItem_addGuiItem.cpp ----
namespace RBX
{
	// Genuine public API, native600f10: attach child to this, release passed owner.
	// Keep observed out-of-line boundary used by all native panel builders.
	void GuiItem::addGuiItem(boost::shared_ptr<GuiItem> item) {
		item->setParent(this);
	}
}
