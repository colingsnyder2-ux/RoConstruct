// 2008-06 native RBX::RelativePanel(const Layout&) (inactive), the out-of-line copy emitted in the GuiBuilder range
// (neighbours GuiItem::addGuiItem 00600f10, PercentPanel ctor 00601050, shared_ptr<RelativePanel> ctor 00601280).
// Declaration and layout from native-headers/gui/Gui.h (RelativePanel offset +0x164; init 00573480 lives in GuiPanels.cpp).
#include "gui/Gui.h"

namespace RBX
{
	// 00600f90 ??0RelativePanel@RBX@@QAE@ABVLayout@1@@Z (registry identity, unique body): TopMenuBar() 005cf6d0, the
	// eleven RelativePanel vtables, offset (Vector2int16, +0x164/+0x166) zeroed, then init(layout) 00573480.
	RelativePanel::RelativePanel(const Layout& layout)
	{
		init(layout);
	}
}

// 2008-06 native RBX::GuiBuilder unit (inactive): 006023d0..00606100 (the player GUI hud builder).
// Layout and addresses in native-headers/GuiHud2008/GuiBuilder2008.h; verified by tests/record_native_gui_hud_builder.py.
// Unit profile + /fp:fast (the Layout / Vector2 x87 stores of every build method).
//
// NATIVE_GUIHUD_PENDING bodies need a declaration the core header lacks (the generated overlay under
// out/native-layouts/gui-hud-builder-pending supplies it; see the recorder):
//   * util/Object.h  Creatable<T>::create with three parameters (create<ArrowPanel> 00602650, create<PercentPanel>
//                    006021e0, create<ImageButton> 00601f00 take three by-value arguments).
// native-headers/gui/Gui.h (pass 2) declares TopMenuBar(const std::string&, Layout::Style, bool = false) (00601fd0 pushes
// 0 at 00602027) and TextDisplay setFontSize / setFontColor / setBorderColor inline (00604dd8, 00604e16, 00604e2e).
#include "GuiHud2008/GuiBuilder2008.h"
#include "gui/HealthHud.h"
#include "gui/ScoreHud.h"
#include "gui/ChatOutput.h"
#include "gui/WidgetChat.h"
#include "gui/WidgetMenuItem.h"
#include "gui/WidgetButtons.h"
#include "gui/EquationDisplay.h"
#include "gui/ArrowPanel.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include <G3D/Color3.h>
#include <boost/lexical_cast.hpp>

namespace RBX
{
	inline Verb* GuiBuilder::getVerb(const std::string& name)
	{
		return workspace->getVerb(name);
	}

#ifdef NATIVE_GUIHUD_PENDING
// removed: dead (OPT:REF), no original identity: GuiBuilder::buildControlHud
#endif

// removed: dead (OPT:REF), no original identity: GuiBuilder::buildMenu
#ifdef NATIVE_GUIHUD_PENDING
// removed: dead (OPT:REF), no original identity: GuiBuilder::buildRightPaletteItems
#endif

// removed: dead (OPT:REF), no original identity: GuiBuilder::buildChatHud
	void GuiBuilder::buildChatMenu(ChatOption* parentOption, std::string parentCode, boost::shared_ptr<UnifiedWidget> parentGui)
	{
		for (size_t i = 0; i < parentOption->children.size(); ++i)
		{
			ChatOption* option = parentOption->children[i];
			std::string code = parentCode + " " + boost::lexical_cast<std::string>(i);

			boost::shared_ptr<ChatWidget> button = Creatable<Instance>::create<ChatWidget>(option->text, code);
			parentGui->addGuiItem(button);

			buildChatMenu(option, code, button);
		}
	}

#ifdef NATIVE_GUIHUD_PENDING
	boost::shared_ptr<TopMenuBar> GuiBuilder::buildChatMenu(Adorn* adorn)
	{
		boost::shared_ptr<PercentPanel> panel = Creatable<Instance>::create<PercentPanel>(Rect::LEFT, Rect::BOTTOM, G3D::Vector2(2.0f, 26.0f));
		panel->setName("ChatMenuPanel");

		boost::shared_ptr<ChatButton> button = Creatable<Instance>::create<ChatButton>(adorn, "Chat");
		panel->addGuiItem(button);

		ChatOption* chatRoot = SafeChat::singleton().getChatRoot();
		std::string code = "";
		buildChatMenu(chatRoot, code, button);

		return panel;
	}
#endif

// removed: dead (OPT:REF), no original identity: GuiBuilder::buildGui
	// The two-parameter create<...> instances whose only callers in this unit are the NATIVE_GUIHUD_PENDING bodies
	// (create<ChatButton> 00602280 from buildChatMenu(Adorn*) 006037c9, create<TopMenuBar> 00601fd0 from
	// buildRightPaletteItems 00602e66, create<MenuSpacer> 006026e0 from buildControlHud 00603da5): instantiated
	// explicitly so that the main build compiles them from the current headers.
	template boost::shared_ptr<ChatButton> Creatable<Instance>::create<ChatButton, Adorn*, const char*>(Adorn*, const char*);
	template boost::shared_ptr<TopMenuBar> Creatable<Instance>::create<TopMenuBar, const char*, Layout::Style>(const char*, Layout::Style);
	template boost::shared_ptr<MenuSpacer> Creatable<Instance>::create<MenuSpacer, float, float>(float, float);
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::shared_ptr<RBX::ChatButton>;
template class boost::shared_ptr<RBX::ChatOutput>;
template class boost::shared_ptr<RBX::ChatWidget>;
template class boost::shared_ptr<RBX::EquationDisplay>;
template class boost::shared_ptr<RBX::HealthHud>;
template class boost::shared_ptr<RBX::MenuItem>;
template class boost::shared_ptr<RBX::MenuSpacer>;
template class boost::shared_ptr<RBX::RelativePanel>;
template class boost::shared_ptr<RBX::ScoreHud>;
template class boost::shared_ptr<RBX::TextDisplay>;
template class boost::shared_ptr<RBX::TopMenuBar>;
template class boost::shared_ptr<RBX::UnifiedWidget>;
template class std::vector<RBX::ChatOption *,std::allocator<RBX::ChatOption *> >;

// RBX::TopMenuBar constructors (2008-06 native, inactive). Sibling methods live in TopMenuBar.cpp.
#include "gui/GUI.h"
#include "util/object.h"

namespace RBX {
// 00573cb0 (??0TopMenuBar@RBX@@QAE@ABV?$basic_string...@W4Style@Layout@1@_N@Z): GuiItem base 005739d0, the
// init() stores inline (0x154 = 0, 0x144 = Color4::clear(), 0x158 = 1), setName 0055af90, then the style and,
// when the flag is set, a guarded static Color4 of 0.6f (0082f838) copied into the backdrop.
TopMenuBar::TopMenuBar(const std::string& name, Layout::Style style, bool translucent)
{
	layoutStyle = Layout::HORIZONTAL;
	backdropColor = G3D::Color4::clear();
	visible = true;
	setName(name);
	layoutStyle = style;
	if (translucent) {
		// INFERRED: guarded local static (guard 00974e50 bit 0, storage 00974e40); the same 0.6f grey as
		// GuiItem::translucentBackdrop() may be what the original inlined here.
		static G3D::Color4 c(0.6f, 0.6f, 0.6f, 0.6f);
		backdropColor = c;
	}
}
}
