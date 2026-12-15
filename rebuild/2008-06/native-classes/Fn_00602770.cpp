// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast /DNATIVE_GUIHUD_PENDING /I{headers}/_scratch_object
// 00602770 private: class boost::shared_ptr<class RBX::TopMenuBar> __thiscall RBX::GuiBuilder::buildMenu(void) as its own unit (hand-written, from from GuiHudBuilder2008.cpp), no afx prelude; body identical to the source unit.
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
	inline Verb* GuiBuilder::getVerb(const std::string& name) { return workspace->getVerb(name); }  // as in GuiHudBuilder2008.cpp (dropped by extract_fn)

	boost::shared_ptr<TopMenuBar> GuiBuilder::buildMenu()
	{
		Layout layout;
		layout.backdropColor = GuiItem::translucentBackdrop();
		boost::shared_ptr<RelativePanel> menu = Creatable<Instance>::create<RelativePanel>(layout);
		menu->setName("MainMenu");

		menu->addGuiItem(Creatable<Instance>::create<MenuItem>(getVerb("TogglePlayMode"), "Tools"));
		menu->addGuiItem(Creatable<Instance>::create<MenuItem>(getVerb("ToggleToolbox"), "Insert"));
		menu->addGuiItem(Creatable<Instance>::create<MenuItem>(getVerb("ToggleFullScreen"), "Fullscreen"));
		menu->addGuiItem(Creatable<Instance>::create<MenuItem>(getVerb("Help"), "Help..."));
		menu->addGuiItem(Creatable<Instance>::create<MenuItem>(getVerb("Exit"), "   Exit"));

		for (unsigned int i = 0; i < menu->numChildren(); ++i)
		{
			GuiItem* item = menu->getGuiItem(i);
			if (item)
				item->setGuiSize(G3D::Vector2(100.0f, 20.0f));
		}

		return menu;
	}
}

