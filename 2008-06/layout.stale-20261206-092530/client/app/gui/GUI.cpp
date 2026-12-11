#include "gui/Gui.h"

namespace RBX {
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
// UnifiedWidget menu handlers of the GUI unit, in source order between onDescendentRemoving 005746a0 and
// processNonFocus 00574980 (openrbx Client/App/gui/GUI.cpp statement shapes); callers: UnifiedWidget::process
// 00574e70 (GuiWidgets2008Chat.cpp: NOTHING -> 00574860, HOVER -> 00574760) and processShown 00574de0
// (pointInRect 00573130 -> 005746e0, else 00574cb0). Rect::pointInRect(Vector2int16) is out of line through the
// widget-rect-2008 profile, as in Widget.cpp.

// INFERRED: unit-local inline definitions (the ScriptFileLoad.cpp getContext pattern). gui/Gui.h declares both out of
// line, but the target handlers inline them: getFocus is the focus (+0x134) pointer read at 00574cbf (no registry
// address: never emitted out of line), and setMenuState (out-of-line copy 005735c0, Inferred_005735c0.cpp) is merged
// into the menuState compare/store at 00574707..00574733 while processShown_OutOfTitle still calls 005735c0 on the
// new focus (00574d3e), as when GUI.cpp defined it ahead of these handlers.
inline GuiItem* GuiItem::getFocus()
{
	return focus.get();
}

// INFERRED: same pattern; getMyRect 00573310 (UnifiedWidgetLayout.cpp) is inlined by the handlers (getPosition slot
// +0x48, getSize slot +0x5c, the x87 adds at 00574e03..00574e32).
inline Rect GuiItem::getMyRect() const
{
	G3D::Vector2 position = getPosition();
	return Rect(position, position + getSize());
}

inline void UnifiedWidget::setMenuState(MenuState state)
{
	if (menuState != state)
	{
		menuState = state;
		onMenuStateChanged();
	}
}

// 005746e0 (registry placeholder func_005746e0)
// Each branch returns used() itself: the target stores GuiResponse +4 before +0 (as UnifiedWidget::process 00574e70);
// rejected: one trailing `return GuiResponse::used()` after the if/else (openrbx shape), which stores +0 first.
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

// 00574760 (registry placeholder func_00574760)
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

// 00574860 (registry placeholder func_00574860)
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
namespace RBX {
GuiItem* GuiItem::getGuiItem(int index)
{
    return dynamic_cast<GuiItem*>(getChild(index));
}
}

namespace RBX {
const GuiItem* GuiItem::getGuiParent() const
{
    return dynamic_cast<const GuiItem*>(getParent());
}
}

namespace RBX {
const G3D::Color4& GuiItem::menuSelect()
{
    static G3D::Color4 c(0.7f, 0.7f, 0.7f, 1.0f);
    return c;
}
}

namespace RBX {
const G3D::Color4& GuiItem::menuEnabledFill()
{
    static G3D::Color4 c(0.3f, 0.3f, 0.3f, 1.0f);
    return c;
}
}

namespace RBX {
const G3D::Color4& GuiItem::menuDisabledFill()
{
    static G3D::Color4 c(0.6f, 0.6f, 0.6f, 1.0f);
    return c;
}
}


namespace RBX
{
#ifdef UNIFIEDWIDGET_OUTOFTITLE_IN_GUI_UNIT
// Pending (batch 42 verify): UnifiedWidgetRecovery_00573570.cpp already defines processShown_OutOfTitle (non-exact
// draft, not assigned here); this GUI-unit variant is also a near miss. Keep one definition: enable this copy and
// retire the other only when this one is proven closer or exact (owner decision).
// 00574cb0 (registry placeholder func_00574cb0): dynamic_cast<UnifiedWidget*>(getFocus()) (RTTI 0092b8d8 ->
// 0094674c), GuiItem::process 00574b10, out-of-line setMenuState 005735c0 on the new focus.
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

// 00574de0 (registry placeholder func_00574de0)
GuiResponse UnifiedWidget::processShown(const GuiEvent& event)
{
	if (getMyRect().pointInRect(event.mousePosition))
		return processShown_InTitle(event);

	return processShown_OutOfTitle(event);
}
}

// 2008-06 native RelativePanel / PercentPanel and Rect positioning helpers (inactive). TopMenuBar::render2d 00574050
// moved to UnifiedWidgetLayout.cpp (the original GUI.cpp unit beside GuiItem::getMyRect 00573310).
// Layouts: native-headers/gui/Gui.h (TopMenuBar backdropColor +0x144, layoutStyle +0x154; RelativePanel xLocation
// +0x15c, yLocation +0x160, offset +0x164; PercentPanel position +0x164) and util/Rect.h. GuiTarget::process 005732d0
// and TopMenuBar::isVisible 00573e00 are inline in-class bodies already (gui/GuiEvent.h, gui/Gui.h).
#include "RbxGraphics/Adorn.h"

namespace RBX
{
	// 00573430 (registry placeholder func_00573430, cdecl): GuiRoot::render2dItem, called by the DataModel GUI
	// render 0057a1b0 (0057a231) with the Adorn and the root GuiItem. Adorn getHeight (+0x18) / getWidth (+0x14)
	// through Vector2int16 into canvasSize, then the item's render2d slot (+0x60). Statement shape of the 2007
	// openrbx gui/GUI.cpp GuiRoot::render2dItem (ROBLOX 0x0058cd90).
	void GuiRoot::render2dItem(Adorn* adorn, GuiItem* item)
	{
		setCanvasSize(G3D::Vector2(G3D::Vector2int16(adorn->getWidth(), adorn->getHeight())));
		item->render2d(adorn);
	}

	// 00573480: setName("RelativePanel") through the Instance vtable, then the Layout fields in this order.
	void RelativePanel::init(const Layout& layout)
	{
		setName("RelativePanel");
		layoutStyle = layout.layoutStyle;
		backdropColor = layout.backdropColor;
		xLocation = layout.xLocation;
		yLocation = layout.yLocation;
		offset = layout.offset;
	}

	// 005737e0: canvas Rect(GuiRoot::canvasSize) inset by offset, positionChild 005cef60 of Rect(getSize()).
	// PARKED (225 of 241 bytes): the original copies the canvasSize temporary into canvas.high before getSize and
	// reads the inset from that copy; this build forwards the temporary. Tried: the chained inset(...).positionChild
	// expression, the two-argument Rect(Vector2::zero(), size) form (identical code), and insetting before getSize.
	G3D::Vector2 RelativePanel::getPosition() const
	{
		Rect canvas(GuiRoot::getCanvasSize());
		Rect me(getSize());
		canvas = canvas.inset(offset);
		return canvas.positionChild(me, xLocation, yLocation).low;
	}

	// 005738e0: GuiRoot::toPixelSize 005736f0 of position, then Rect::positionPoint 005cef00.
	G3D::Vector2 PercentPanel::getPosition() const
	{
		Rect canvas(GuiRoot::getCanvasSize());
		G3D::Vector2 pixelPosition = GuiRoot::toPixelSize(position);
		return canvas.positionPoint(pixelPosition, xLocation, yLocation);
	}
	// Rect::positionPoint 005cef00 / positionChild 005cef60 live in RectPositioning.cpp (their own original unit).
}

namespace RBX {
PercentPanel::PercentPanel(Rect::Location xLoc, Rect::Location yLoc, const G3D::Vector2 pos)
	: TopMenuBar(), xLocation(xLoc), yLocation(yLoc), position(pos)
{
}
}

namespace RBX
{
	// Independently verified against 2008-06 address 00574570; inactive provider.
	int TextDisplay::getFontSize() const
	{
		return fontSize;
	}
}

namespace RBX {
std::string TextDisplay::getLabel() const
{
	return label;
}
}

namespace RBX {
void TextDisplay::render2d(Adorn* adorn)
	{
		label2d(adorn, getLabel(), fontColor, borderColor, align);
	}
}

namespace RBX {
__declspec(noinline) void TextDisplay::init()
	{
		setGuiSize(G3D::Vector2(180.0f, 30.0f));
		fontSize = 18;
		fontColor = G3D::Color3::purple();
		borderColor = G3D::Color4::zero();
		align = Adorn::XALIGN_LEFT;
	}
}

namespace RBX {
TextDisplay::TextDisplay(const std::string& name, const std::string& text)
	{
		init();
		setName(name);
		label = text;
	}
}

namespace RBX {
GuiRoot::GuiRoot()
		: GuiItem()
	{
		setName("GuiRoot");
	}
}

namespace RBX {
G3D::Vector2 GuiRoot::toPixelSize(const G3D::Vector2& percent)
{
	G3D::Vector2 pixelSize(0, 0);
	if (canvasSize.y > 0.75f * canvasSize.x)
		pixelSize = (0.01f * percent) * G3D::Vector2(canvasSize.x, 0.75f * canvasSize.x);
	else
		pixelSize = (0.01f * percent) * G3D::Vector2(1.33f * canvasSize.y, canvasSize.y);
	return pixelSize;
}
}

namespace RBX {
class Instance;
namespace Network {
class Player;
class Client { public: static bool clientIsPresent(const Instance* context, bool testInDatamodel); };
class Server { public: static bool serverIsPresent(const Instance* context, bool testInDatamodel); };
class Players { public: static Player* findLocalPlayer(const Instance* context); };
}
}

using namespace RBX;
using namespace RBX::Network;

// INFERRED: ABI is cdecl with one Instance* arg (arg read at [esp+0x10] after 3 pushes, plain ret)
extern "C" int fn_00574fe0(const Instance* context)
{
    bool client = Client::clientIsPresent(context, true);
    bool server = Server::serverIsPresent(context, true);
    bool hasPlayer = Players::findLocalPlayer(context) != 0;
    if (server)
        return 0;
    if (client)
        return hasPlayer ? 1 : 2;
    return hasPlayer ? 3 : 4;
}

// 2008-06 native RBX::EquationDisplay unit (inactive): 00656a50..00656bf0.
// Layout and addresses in native-headers/gui/EquationDisplay.h; verified by tests/record_native_widget.py.
#include "gui/EquationDisplay.h"

namespace RBX
{
	EquationDisplay::EquationDisplay(const std::string& name, const std::string& equation)
		: TextDisplay(name, name),
		  equation(equation)
	{
	}
}

// 2008-06 native RBX::GuiRoot::render2d (placeholder func_00573c00, 167 B, `ret 4`), inactive; the GUI.cpp unit range
// beside GuiRoot() 00573b10. Identity: slot 24 of the GuiRoot vtable 0082f9fc (RTTI .?AVGuiRoot@RBX@@). Body: Adorn
// getHeight (+0x18) / getWidth (+0x14) through Vector2int16 into the GuiRoot::canvasSize static 00974d78 / 00974d7c
// (setCanvasSize has no out-of-line copy), then for each child (numChildren 0048ae20, children +0x108)
// dynamic_cast<GuiItem*> and the render2d slot (+0x60). Statement shape of the 2007 analog (gui/GUI.cpp); flags from
// the sibling gui unit GuiPanels.cpp without its widget-rect profile (no Rect use here).

namespace RBX
{
	// 00573c00
	void GuiRoot::render2d(Adorn* adorn)
	{
		setCanvasSize(G3D::Vector2(G3D::Vector2int16(adorn->getWidth(), adorn->getHeight())));

		for (unsigned int i = 0; i < numChildren(); ++i)
		{
			Instance* instance = getChild(i);   // native Instance.h: (*children)[i].get()
			GuiItem* item = dynamic_cast<GuiItem*>(instance);

			if (item != NULL)
				item->render2d(adorn);
		}
	}
}
