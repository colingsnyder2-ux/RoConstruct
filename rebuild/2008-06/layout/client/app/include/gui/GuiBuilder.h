// GuiBuilder.h
// Declares ChatOption, SafeChat, GuiBuilder.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "gui/Gui.h"
#include "v8tree/Verb.h"
#include <boost/scoped_ptr.hpp>
#include <vector>
#include <string>

struct NativeGuiHudBuilderLayout;
class XmlElement;

namespace RBX
{
	class DataModel;
	class Workspace;
	class UnifiedWidget;

	class ChatOption
	{
	public:
		std::vector<ChatOption*> children;                           // +0x00 (006034f7)
		std::string text;                                            // +0x18 (006035a7)

	public:
		ChatOption(std::string text);                                // 00658170 (new(0x34) in loadChildren 0065840d)
		ChatOption();                                                // 00658100 (new(0x34) in loadChatTree 00658712)
		~ChatOption();                                               // 00658200 (evidence name)
	};

	class SafeChat
	{
	private:
		boost::scoped_ptr<ChatOption> chatRoot;                      // +0x00 (00603808)

	public:
		SafeChat()                                                   // inline in SafeChat_singleton 006587e0
		{
			loadChatTree();
		}
		ChatOption* getChatRoot()
		{
			return chatRoot.get();
		}
		std::string getMessage(std::vector<std::string> code);       // 006584e0
	private:
		void loadChatTree();                                         // 00658660
		void loadChildren(ChatOption* parent, const XmlElement* parentElement);  // 00658360
	public:
		static SafeChat& singleton();                                // 00658880
	};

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
