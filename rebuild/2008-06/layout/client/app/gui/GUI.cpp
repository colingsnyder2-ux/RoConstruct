#include "gui/Gui.h"

namespace RBX {
GuiItem::GuiItem() : guiSize(0, 0) { setName("Unnamed GuiItem"); }
}

// removed: dead (OPT:REF), no original identity: GuiItem::onDescendentRemoving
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

// removed: dead (OPT:REF), no original identity: GuiItem::getMyRect
inline void UnifiedWidget::setMenuState(MenuState state)
{
	if (menuState != state)
	{
		menuState = state;
		onMenuStateChanged();
	}
}

// removed: dead (OPT:REF), no original identity: UnifiedWidget::processNothing
}

// removed: dead (OPT:REF), no original identity: GuiItem::process
// removed: dead (OPT:REF), no original identity: GuiItem::processNonFocus
namespace RBX {
// removed: dead (OPT:REF), no original identity: GuiItem::getGuiItem
}

namespace RBX {
// removed: dead (OPT:REF), no original identity: GuiItem::getGuiParent
}

namespace RBX {
// removed: dead (OPT:REF), no original identity: GuiItem::menuSelect
}

namespace RBX {
// removed: dead (OPT:REF), no original identity: GuiItem::menuEnabledFill
}

namespace RBX {
// removed: dead (OPT:REF), no original identity: GuiItem::menuDisabledFill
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

// removed: dead (OPT:REF), no original identity: UnifiedWidget::processShown
}

// 2008-06 native RelativePanel / PercentPanel and Rect positioning helpers (inactive). TopMenuBar::render2d 00574050
// moved to UnifiedWidgetLayout.cpp (the original GUI.cpp unit beside GuiItem::getMyRect 00573310).
// Layouts: native-headers/gui/Gui.h (TopMenuBar backdropColor +0x144, layoutStyle +0x154; RelativePanel xLocation
// +0x15c, yLocation +0x160, offset +0x164; PercentPanel position +0x164) and util/Rect.h. GuiTarget::process 005732d0
// and TopMenuBar::isVisible 00573e00 are inline in-class bodies already (gui/GuiEvent.h, gui/Gui.h).
#include "RbxGraphics/Adorn.h"

namespace RBX
{
// removed: dead (OPT:REF), no original identity: PercentPanel::getPosition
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
