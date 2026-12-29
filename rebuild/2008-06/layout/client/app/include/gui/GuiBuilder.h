// GuiBuilder.h
// Declares ChatOption, SafeChat, GuiBuilder.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "gui/Gui.h"
#include "v8tree/Verb.h"
#include "v8datamodel/SafeChat.h"
#include <boost/scoped_ptr.hpp>
#include <vector>
#include <string>

struct NativeGuiHudBuilderLayout;

namespace RBX
{
	class DataModel;
	class Workspace;
	class UnifiedWidget;

	class GuiBuilder
	{
	private:
		DataModel* dataModel;                                        // +0x00 (00605c50)
		Workspace* workspace;                                        // +0x04 (00605c4a)

	private:
		boost::shared_ptr<TopMenuBar> buildMenu();                   // 00602770
		boost::shared_ptr<TopMenuBar> buildRightPalette(Adorn*);     // 00604070
		boost::shared_ptr<TopMenuBar> buildScoreHud();               // 00603920
		boost::shared_ptr<TopMenuBar> buildControlHud(Adorn*, int);  // 00603c60
		boost::shared_ptr<TopMenuBar> buildChatHud();                // 00603330
		void buildChatMenu(ChatOption*, std::string, boost::shared_ptr<UnifiedWidget>);  // 006034d0
		boost::shared_ptr<TopMenuBar> buildChatMenu(Adorn*);         // 00603730
		boost::shared_ptr<TopMenuBar> buildHealthHud();              // 00603ac0
		boost::shared_ptr<TopMenuBar> buildStatsHud1();              // 006041d0
		boost::shared_ptr<TopMenuBar> buildStatsHud2();              // 00604f30
		void buildRightPaletteItems(Adorn*, boost::shared_ptr<TopMenuBar>);  // 00602cb0
		Verb* getVerb(const std::string&);                           // inline (0060285d)
	public:
		void buildGui(Adorn*, DataModel*, Workspace*);               // 00605c20
		friend struct ::NativeGuiHudBuilderLayout;
	};
}
