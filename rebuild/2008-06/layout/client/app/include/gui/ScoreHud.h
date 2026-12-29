// ScoreHud.h
// Declares HUD, chat, and widget classes (ScoreHud, HealthHud, ChatOutput, ArrowPanel, EquationDisplay).
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "gui/Gui.h"
#include "gui/Widget.h"
#include "gui/GuiDraw.h"
#include "gui/ProfanityFilter.h"
#include "Network/Players.h"
#include "util/RunStateOwner.h"
#include "v8world/Controller.h"
#include <deque>
#include <map>

namespace RBX
{
	class RunService;

	namespace Network
	{
		class Players;
	}

	// The player-name hash renderFFALeaderboard 0065556e and the ChatLine constructor 0065061e pass to
	// Color::colorFromIndex8 (low three bits): 00669f60, cdecl, one const std::string&, returns the 31-bit hash of the
	// characters (00669f10, seed 0xf8c9, multiplier 0x5c6b7). No evidence name; this name is a codegen analog.
	unsigned int stringHash(const std::string&);

	// BoardData: the FFA / player-list table built by ScoreHud::BuildBoardData 00654d20. Not polymorphic; 0x30 bytes
	// (00654080 constructs data at +0x00 and fields at +0x18, the two 0x18-byte std::vectors of this STL build;
	// SetSize 00654630 resizes data (00654170), each row (vector<string>::resize 00446190) and fields).
	class BoardData
	{
	public:
		std::vector<std::vector<std::string> > data;                 // +0x00 (00654080)
		std::vector<std::string> fields;                             // +0x18 (00654080)

	public:
		BoardData()                                                  // 00654080
		{
		}
		void SetSize(int dataSize, int fieldSize)                    // 00654630
		{
			data.resize(dataSize);
			for (int i = 0; i < dataSize; ++i)
				data[i].resize(fieldSize);
			fields.resize(fieldSize);
		}
		void AddField(std::string fieldName, int position)           // 00650ef0
		{
			fields[position] = fieldName;
		}
	};

	class Team;

	// LeaderboardData: the team table renderTeamDeathmatchLeaderboard 00655a20 builds on its stack. Not polymorphic;
	// constructor 00655970, destructor 006558f0. CompileData 00654860 reads context [this + 0x78] and the members at
	// +0x00 (statNamesList), +0x18 / +0x38 / +0x58 (the three 0x20-byte maps of this STL build); 0x7c bytes.
	class LeaderboardData
	{
	public:
		std::vector<std::string> statNamesList;                      // +0x00
		std::map<Team*, std::vector<std::string> > playersByTeamList; // +0x18 (00654b8f)
		std::map<std::string, std::map<std::string, int> > statMap; // +0x38 (00654bc5)
		std::map<Team*, std::map<std::string, int> > teamTotals;     // +0x58 (00654c08)
	private:
		Instance* context;                                           // +0x78 (0065487d)

	public:
		LeaderboardData(Instance* context)                           // 00655970
			: context(context)
		{
		}
		void CompileData();                                          // 00654860

	private:
		void AddTuple(std::string playerName, Team* team, std::string statName, int statValue);  // 006546d0
	};

	class ScoreHud : public GuiItem,
					 public Listener<Instance, ChildAdded>,
					 public Listener<Instance, ChildRemoved>
	{
	protected:
		enum BoardType
		{
			PLAYER_LIST,
			FFA,
			TEAM_DEATHMATCH,
			TEAM_LIST
		};

	protected:
		RunService* runService;                                      // +0x14c (00652617)
		Network::Players* players;                                   // +0x150 (00652629)

	protected:
		virtual void onServiceProvider(const ServiceProvider*, const ServiceProvider*);  // slot 12, 00652600
		virtual void onEvent(const Instance*, ChildRemoved);         // 00651210
		virtual void onEvent(const Instance*, ChildAdded);           // 00651210
		virtual void render2d(Adorn*);                               // slot 24, 00656430
		void renderTeamDeathmatchLeaderboard(Adorn*, BoardType);     // 00655a20
		void renderFFALeaderboard(Adorn*);                           // 006551e0
		void BuildBoardData(BoardData&);                             // 00654d20
		BoardType DetermineBoardType();                              // 006512e0
	public:
		ScoreHud(const ServiceProvider*);                            // 00652510
		virtual ~ScoreHud();                                         // 00650f80
	};

	class EquationDisplay : public TextDisplay
	{
	private:
		std::string equation;                                        // +0x188

	protected:
		virtual std::string getLabel() const;                        // slot 25, 00656940
	public:
		EquationDisplay(const std::string&, const std::string&);     // 00656a50
	};

	class Visit;

	class HealthHud : public GuiItem
	{
	private:
		boost::shared_ptr<Visit> visit;                              // +0x144

	private:
		virtual void render2d(Adorn*);                               // slot 24, 00656690
	public:
		HealthHud();                                                 // 00656490
	};

	class KeyButton : public Widget
	{
	private:
		SDLKey keyCode;                                              // +0x148
	protected:
		bool keyIsDown;                                              // +0x14c (read by ImageKeyButton::render2d 0064f021)

	protected:
		virtual void onDown(const UIEvent&);                         // slot 27, 0064efd0
		virtual void onUp(const UIEvent&);                           // slot 28, 0064eff0
		virtual GuiResponse process(const GuiEvent&);                // 0064ef90
	public:
		KeyButton(const std::string&, SDLKey);                       // 0064f110
	};

	class ImageWidget : public Widget
	{
	private:
		GuiDrawImage guiImageDraw;                                   // +0x148

	public:
		ImageWidget(Adorn*, const std::string&);                     // 0064f1c0
		virtual void render2d(Adorn*);                               // slot 24, 0064f070
		virtual G3D::Vector2 getSize() const;                        // slot 23, 0064f280
	};

	class ImageButton : public VerbWidget
	{
	protected:
		GuiDrawImage guiImageDraw;                                   // +0x14c

	public:
		ImageButton(Adorn*, Verb*, const std::string&);              // 0064f340
		virtual void render2d(Adorn*);                               // slot 24, 0064f0c0
		virtual G3D::Vector2 getSize() const;                        // slot 23, 0064f410
	};

	class ImageKeyButton : public KeyButton
	{
	private:
		GuiDrawImage imageDraw;                                      // +0x150

	public:
		ImageKeyButton(Adorn*, const std::string&, SDLKey);          // 0064f500
		virtual void render2d(Adorn*);                               // slot 24, 0064f010
		virtual G3D::Vector2 getSize() const;                        // slot 23, 0064f5c0
	};

	class DataModel;

	class ArrowPanel : public TopMenuBar
	{
	protected:
		DataModel* dataModel;                                        // +0x15c
		Controller::ControllerType controller;                       // +0x160

	public:
		ArrowPanel(Adorn*, DataModel*, Controller::ControllerType);  // 00657780
		virtual bool isVisible() const;                              // slot 21, 00656db0
		virtual G3D::Vector2 getSize() const;                        // slot 23, 00656bf0
		void init(RBX::Adorn *,const std::string&,const std::string&,const std::string&,const std::string&,const std::string&,SDLKey,SDLKey,SDLKey,SDLKey);
	};

	class ArrowButton : public ImageKeyButton
	{
	private:
		DataModel* dataModel;                                        // +0x188
		Controller::ControllerType controller;                       // +0x18c

	public:
		ArrowButton(Adorn*, const std::string&, SDLKey, Controller::ControllerType, DataModel*);  // 006570a0
		virtual bool isEnabled();                                    // slot 30, 00657be0
		};

	class ChatWidget : public UnifiedWidget
	{
	private:
		std::string code;                                            // +0x148

	private:
		virtual void onMenuStateChanged();                           // slot 25, 0064e8a0
		virtual GuiResponse process(const GuiEvent&);                // 0064ead0
	public:
		ChatWidget(const std::string&, std::string);                 // 0064e8c0
	};

	class UnifiedImageWidget : public UnifiedWidget
	{
	protected:
		GuiDrawImage guiImageDraw;                                   // +0x148

	public:
		UnifiedImageWidget(Adorn*, const std::string&);              // 00601c50
		virtual void render2dMe(Adorn*);                             // slot 28, 0064e840
		virtual G3D::Vector2 getSize() const;                        // slot 23, 0064f280
	};

	class ChatButton : public UnifiedImageWidget
	{
	private:
		virtual bool isVisible() const;                              // slot 21, 0064ea90
	public:
		ChatButton(Adorn*, const std::string&);                      // 00601d00
	};

	class ChatLine
	{
	public:
		G3D::Color3 userColor;                                       // +0x00
		std::string user;                                            // +0x0c
		std::string message;                                         // +0x28
		float dieTime;                                               // +0x44
		bool profane;                                                // +0x48

	public:
		ChatLine(Network::Player*, const std::string&, float);       // 00650560
	};

	class ChatOutput : public GuiItem,
					   public Listener<Network::Players, Network::ChatMessage>,
					   public Listener<RunService, Heartbeat>
	{
	private:
		RunService* runService;                                      // +0x14c
		Network::Players* players;                                   // +0x150
		ProfanityFilter filter;                                      // +0x154
		std::deque<ChatLine*> fifo;                                  // +0x174
		float time;                                                  // +0x194

	private:
		void removeOldest();                                         // 0064fd70
		bool frontIsOld();                                           // inlined into onEvent 0064fe10 (the loop condition; donor: void)
		bool ParseCommand(Network::ChatMessage);                     // 00650660 (ChatOutputCommands.cpp)
		virtual void onServiceProvider(const ServiceProvider*, const ServiceProvider*);  // slot 12, 00650c00
		virtual void onEvent(const Network::Players*, Network::ChatMessage);            // 00650cc0
		virtual void onEvent(const RunService*, Heartbeat);          // 0064fe10
		virtual void render2d(Adorn*);                               // slot 24, 0064fe90 (ChatOutputCommands.cpp)
	public:
		ChatOutput();                                                // 0064fb60
		virtual ~ChatOutput();                                       // 00650440
	};
}
