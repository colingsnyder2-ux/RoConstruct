// ScoreHud.cpp
// Leaderboard HUD: free-for-all and team scoreboards built from players' leaderstats.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "gui/ScoreHud.h"
#include "v8datamodel/LocalBackpack.h"
#include "Network/Players.h"
#include "v8datamodel/Value.h"
#include "v8datamodel/Teams.h"
#include "util/Color.h"
#include "script/LuaArguments.h"
#include "util/RunStateOwner.h"
#include "v8tree/ServiceFind.h"

#include "gui/HealthHud.h"
#include "v8datamodel/Visit.h"
#include "humanoid/Humanoid.h"
#include "gui/Widget.h"

struct NativeWidgetLayout;

namespace RBX
{
	class MenuItem : public VerbWidget
	{
	private:
		std::string accelerator;                                     // +0x14c

	protected:
		virtual bool canLoseFocus();                                 // slot 17, 00565950
	public:
		MenuItem(Verb*, const std::string&);                         // 0064ebf0
		virtual void render2d(Adorn*);                               // slot 24, 0064edb0 (not attempted)
		friend struct ::NativeWidgetLayout;
	};
}
#include "gui/ArrowPanel.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "gui/EquationDisplay.h"
#include "Network/Client.h"
#include "gui/WidgetChat.h"
#include "util/Sound.h"
#include "gui/GuiBuilder.h"
#include "gui/ChatOutput.h"
#include "v8datamodel/SafeChat.h"
#include "v8datamodel/GameSettings.h"
namespace RBX
{
	ScoreHud::~ScoreHud() {}

	void ScoreHud::onEvent(const Instance*, ChildAdded) {}

	void ScoreHud::onEvent(const Instance*, ChildRemoved) {}

	ScoreHud::ScoreHud(const ServiceProvider* serviceProvider) : runService(NULL), players(NULL)
	{
		runService = ServiceProvider::find<RunService>(serviceProvider);
		players = ServiceProvider::find<Network::Players>(serviceProvider);
	}

	void ScoreHud::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		runService = ServiceProvider::find<RunService>(newProvider);
		players = ServiceProvider::find<Network::Players>(newProvider);
	}

	// Picks player list, team list or team deathmatch from whether there are stats and teams.
	ScoreHud::BoardType ScoreHud::DetermineBoardType()
	{
		BoardType type = PLAYER_LIST;
		bool hasStats = false;
		bool hasTeams = false;
		if (players)
		{
			{
				boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > list = players->getPlayers();
				for (size_t i = 0; i < list->size(); ++i)
				{
					Network::Player* player = static_cast<Network::Player*>(list->at(i).get());
					if (player->findFirstChildByName("leaderstats"))
						hasStats = true;
					if (!player->getNeutral())
						hasTeams = true;
				}
			}
			if (hasStats)
				type = FFA;
			if (hasTeams)
				type = TEAM_LIST;
			if (hasStats && hasTeams)
				type = TEAM_DEATHMATCH;
		}
		return type;
	}

	// Draws the leaderboard variant that fits the current board type.
	void ScoreHud::render2d(Adorn* adorn)
	{
		switch (DetermineBoardType())
		{
		case PLAYER_LIST:
			renderFFALeaderboard(adorn);
			break;
		case TEAM_DEATHMATCH:
			renderTeamDeathmatchLeaderboard(adorn, TEAM_DEATHMATCH);
			break;
		case TEAM_LIST:
			renderTeamDeathmatchLeaderboard(adorn, TEAM_LIST);
			break;
		case FFA:
			renderFFALeaderboard(adorn);
			break;
		}
	}

	// Draws the free-for-all leaderboard with one column per stat.
	void ScoreHud::renderFFALeaderboard(Adorn* adorn)
	{
		bool hasStats = true;
		BoardData data;
		BuildBoardData(data);
		if (data.fields.empty())
			return;
		if (data.fields.size() == 1)
			hasStats = false;

		G3D::Rect2D viewport = adorn->getViewport();
		float viewportWidth = viewport.width();
		float scale = viewportWidth * (1.0f / 1024.0f);
		float row = scale * 14.0f;
		float width = viewportWidth * 0.33f;
		if (!hasStats)
			width *= 0.5f;
		float height = (data.data.size() + 2.5f) * row;
		setGuiSize(G3D::Vector2(width, height));

		Rect rect = getMyRect();
		adorn->rect2d(rect.toRect2D(), GuiItem::translucentBackdrop());
		for (unsigned col = 0; col < data.fields.size(); ++col)
		{
			float extent = rect.high.x - rect.low.x;
			G3D::Vector2 position(rect.low.x, rect.low.y);
			if (col)
				position.x += extent * 0.5f + extent * 0.5f / data.fields.size() * (col - 1);
			adorn->drawFont2D(data.fields[col], position, row, G3D::Color4(G3D::Color3::white(), 1),
			    G3D::Color4::zero(), Adorn::XALIGN_LEFT, Adorn::YALIGN_TOP, Adorn::PROPORTIONAL_SPACING);
		}
		rect.low.y += row * 2;
		for (unsigned col = 0; col < data.fields.size(); ++col)
		{
			for (unsigned index = 0; index < data.data.size(); ++index)
			{
				G3D::Color3 color = G3D::Color3::white();
				if (!col)
					color = Color::colorFromIndex8(stringHash(data.data[index][0]) & 7);
				float extent = rect.high.x - rect.low.x;
				G3D::Vector2 position(rect.low.x, rect.low.y);
				if (col)
					position.x += extent * 0.5f + extent * 0.5f / data.fields.size() * (col - 1);
				position.y += index * row;
				adorn->drawFont2D(data.data[index][col], position, row, G3D::Color4(color, 1), G3D::Color4::zero(),
				    Adorn::XALIGN_LEFT, Adorn::YALIGN_TOP, Adorn::PROPORTIONAL_SPACING);
			}
		}
	}

	// Records a player's stat value under their team, noting new stat names and players.
	void LeaderboardData::AddTuple(std::string playerName, Team* team, std::string statName, int statValue)
	{
		if (std::find(statNamesList.begin(), statNamesList.end(), statName) == statNamesList.end())
			statNamesList.push_back(statName);

		if (std::find(playersByTeamList[team].begin(), playersByTeamList[team].end(), playerName) ==
		    playersByTeamList[team].end())
			playersByTeamList[team].push_back(playerName);

		statMap[playerName][statName] = statValue;
	}

	// Collects every player's team and leaderstats values into the leaderboard data.
	void LeaderboardData::CompileData()
	{
		Network::Players* players = ServiceProvider::find<Network::Players>(context);
		Teams* teams = ServiceProvider::create<Teams>(context);
		boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > teamList = teams->getTeams();
		boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > list = players->getPlayers();
		for (size_t i = 0; i < list->size(); ++i)
		{
			Network::Player* player = static_cast<Network::Player*>(list->at(i).get());
			playersByTeamList[teams->getTeamFromPlayer(player)].push_back(player->getName());
			Instance* stats = player->findFirstChildByName("leaderstats");
			if (stats)
			{
				for (size_t j = 0; j < stats->numChildren(); ++j)
				{
					IntValue* value = dynamic_cast<IntValue*>(stats->getChild(j));
					if (value)
						AddTuple(player->getName(), teams->getTeamFromPlayer(player), value->getName(),
						    IntValue::desc_Value.getValue(value));
				}
			}
		}
		if (!teams)
			return;
		for (size_t i = 0; i < teams->numChildren(); ++i)
		{
			Team* team = dynamic_cast<Team*>(teams->getChild(i));
			if (!team)
				continue;
			for (size_t j = 0; j < statNamesList.size(); ++j)
			{
				teamTotals[team][statNamesList[j]] = 0;
				for (size_t k = 0; k < playersByTeamList[team].size(); ++k)
				{
					int statValue = statMap[playersByTeamList[team][k]][statNamesList[j]];
					teamTotals[team][statNamesList[j]] += statValue;
				}
			}
		}
	}

	// Draws the leaderboard grouped by team.
	void ScoreHud::renderTeamDeathmatchLeaderboard(Adorn* adorn, BoardType mode)
	{
		LeaderboardData data(this);
		data.CompileData();
		Teams* teams = ServiceProvider::find<Teams>(this);
		if (!teams)
			return;
		G3D::Rect2D viewport = adorn->getViewport();
		float scale = viewport.width() / 1024.0f;
		float row = 14.0f * scale;
		if (mode == TEAM_DEATHMATCH)
		{
			size_t teamCount = teams->numChildren();
			int playerCount = players->numPlayers();
			float leaderboardSizeX = scale * 320.0f;
			float leaderboardSizeY = playerCount + (teamCount + 1) * 3;
			setGuiSize(G3D::Vector2(leaderboardSizeX, leaderboardSizeY * row));
		}
		else
		{
			size_t teamCount = teams->numChildren();
			int playerCount = players->numPlayers();
			float leaderboardSizeX = scale * 240.0f;
			float leaderboardSizeY = playerCount + teamCount * 3 + 2;
			setGuiSize(G3D::Vector2(leaderboardSizeX, leaderboardSizeY * row));
		}
		Rect rect = getMyRect();
		adorn->rect2d(rect.toRect2D(), GuiItem::translucentBackdrop());
		if (mode == TEAM_DEATHMATCH)
		{
			for (unsigned col = 0; col < data.statNamesList.size() + 1; ++col)
			{
				float width = rect.high.x - rect.low.x;
				G3D::Vector2 position = rect.low;
				std::string label("Team");
				if (col)
				{
					position.x += width * 0.5f + width * 0.5f / data.statNamesList.size() * (col - 1);
					label = data.statNamesList[col - 1];
				}
				adorn->drawFont2D(label, position, row, G3D::Color4(G3D::Color3::white(), 1), G3D::Color4::zero(),
				    Adorn::XALIGN_LEFT, Adorn::YALIGN_TOP, Adorn::PROPORTIONAL_SPACING);
			}
			rect.low.y += row;
		}
		for (unsigned teamIndex = 0; teamIndex < teams->numChildren(); ++teamIndex)
		{
			Team* team = dynamic_cast<Team*>(teams->getChild(teamIndex));
			if (!team)
				continue;
			for (unsigned col = 0; col < data.statNamesList.size() + 1; ++col)
			{
				float width = rect.high.x - rect.low.x;
				G3D::Vector2 position = rect.low;
				std::string label = team->getName();
				if (col)
				{
					position.x += width * 0.5f + width * 0.5f / data.statNamesList.size() * (col - 1);
					label = boost::lexical_cast<std::string>(data.teamTotals[team][data.statNamesList[col - 1]]);
				}
				G3D::Color4 teamColor(team->getTeamColor().color3(), 1);
				adorn->drawFont2D(label, position, row, teamColor, G3D::Color4(0, 0, 0, 1), Adorn::XALIGN_LEFT,
				    Adorn::YALIGN_TOP, Adorn::PROPORTIONAL_SPACING);
			}
			rect.low.y += row;
			adorn->line2d(G3D::Vector2(rect.low.x + 2, rect.low.y + 7), G3D::Vector2(rect.high.x - 2, rect.low.y + 7),
			    G3D::Color4(team->getTeamColor().color3(), 1));
			rect.low.y += row;
			for (unsigned player = 0; player < data.playersByTeamList[team].size(); ++player)
			{
				for (unsigned col = 0; col < data.statNamesList.size() + 1; ++col)
				{
					float width = rect.high.x - rect.low.x;
					G3D::Vector2 position = rect.low;
					std::string label = data.playersByTeamList[team][player];
					if (col)
					{
						position.x += (width * 0.5f + width * 0.5f / data.statNamesList.size() * (col - 1));
						int statValue = data.statMap[data.playersByTeamList[team][player]][data.statNamesList[col - 1]];
						label = boost::lexical_cast<std::string>(statValue);
					}
					else
					{
						position.x += 5.0f;
					}
					adorn->drawFont2D(label, position, row, G3D::Color4(team->getTeamColor().color3(), 1),
					    G3D::Color4::zero(), Adorn::XALIGN_LEFT, Adorn::YALIGN_TOP, Adorn::PROPORTIONAL_SPACING);
					if (!col)
						position.x -= 5.0f;
				}
				rect.low.y += row;
			}
			rect.low.y += row;
		}
	}

// INFERRED: name of 005ad6d0, which collects a script's return values

	// Reads the given number of Lua values from the stack into a new vector.
	void readReturnValues(std::auto_ptr<std::vector<Reflection::Value> >& values, lua_State* L, unsigned int count)
	{
		values.reset(new std::vector<Reflection::Value>(count));

		for (unsigned int i = 0; i < count;)
		{
			Reflection::Value& value = values->at(i);
			++i;
			Lua::LuaArguments2008::get(L, i, value, true);
		}
	}

	// Gathers field names and each player's leaderstats values into the board data.
	void ScoreHud::BuildBoardData(BoardData& board)
	{
		if (!players)
			return;
		boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > list = players->getPlayers();
		for (size_t i = 0; i < list->size(); ++i)
		{
			Instance* player = list->at(i).get();
			Instance* stats = player->findFirstChildByName("leaderstats");
			if (stats)
			{
				board.SetSize((int)list->size(), (int)stats->numChildren() + 1);
				board.AddField("Player", 0);
				for (size_t j = 0; j < stats->numChildren(); ++j)
					board.AddField(stats->getChild(j)->getName(), (int)j + 1);
				board.data[i][0] = player->getName();
				for (size_t j = 0; j < stats->numChildren(); ++j)
				{
					dynamic_cast<IntValue*>(stats->getChild(j));
					int value = IntValue::desc_Value.getValue(stats->getChild(j));
					board.data[i][j + 1] = boost::lexical_cast<std::string>(value);
				}
			}
			else
			{
				board.SetSize((int)list->size(), 1);
				board.AddField("Player List", 0);
				board.data[i][0] = player->getName();
			}
		}
		for (size_t i = 0; i < list->size(); ++i)
		{
			if (board.data[i][0].size() > 16)
				board.data[i][0].resize(16);
		}
	}

	HealthHud::HealthHud()
	{
		setGuiSize(G3D::Vector2(10.0f, 100.0f));
	}

	// Sizes the health bar from the viewport and draws it for the local humanoid.
	void HealthHud::render2d(Adorn* adorn)
	{
		G3D::Rect2D viewport = adorn->getViewport();
		float height = viewport.height() * 0.125f;
		setGuiSize(G3D::Vector2(height * 0.1f, height));

		int textSize = (int)(height * 0.18f);

		if (!visit)
			visit = shared_from(ServiceProvider::find<Visit>(this));

		if (visit)
		{
			if (Humanoid* humanoid = Humanoid::getLocalHumanoidFromContext(this))
			{
				Rect rect = getMyRect();
				Rect greenBarRect = rect;
				Rect redBarRect = rect;

				greenBarRect.low.y =
				    rect.high.y - (rect.high.y - rect.low.y) * (humanoid->getHealth() / humanoid->getMaxHealth());
				redBarRect.high.y = greenBarRect.low.y;

				adorn->rect2d(greenBarRect.toRect2D(), G3D::Color4(Color::lightGreen(), 1.0f));
				adorn->rect2d(redBarRect.toRect2D(), G3D::Color4(G3D::Color3::red(), 1.0f));

				G3D::Color4 textColor(G3D::Color3::blue(), 1.0f);
				adorn->drawFont2D("Health", rect.positionPoint(Rect::CENTER, Rect::BOTTOM), textSize, textColor,
				    G3D::Color4::clear(), Adorn::XALIGN_CENTER, Adorn::YALIGN_TOP, Adorn::PROPORTIONAL_SPACING);
			}
		}
	}

// thiscall helper at 0x452b40, declared per the fixed convention.
// INFERRED: the return type is a pointer-sized value.

	GuiResponse Widget::processMouse(const GuiEvent& event)
	{
		bool inWidget = getMyRect().pointInRect(event.mousePosition);

		switch (widgetState)
		{
			case NOTHING:
			case HOVER:
				if (inWidget)
				{
					if (!isEnabled())
					{
						widgetState = NOTHING;
						return GuiResponse::used();
					}

					switch (event.eventType)
					{
						case GuiEvent::MOUSE_LEFT_BUTTON_DOWN:
							widgetState = DOWN_OVER;
							onDown(event);
							return GuiResponse::used();

						case GuiEvent::MOUSE_MOVE:
							widgetState = HOVER;
							return GuiResponse::used();

						default:
							return GuiResponse::used();
					}
				}
				else
				{
					widgetState = NOTHING;
					return GuiResponse::notUsed();
				}

			case DOWN_OVER:
				switch (event.eventType)
				{
					case GuiEvent::MOUSE_LEFT_BUTTON_DOWN:
						return GuiResponse::used();

					case GuiEvent::MOUSE_LEFT_BUTTON_UP:
						widgetState = NOTHING;
						onUp(event);

						if (inWidget)
						{
							onClick(event);
							return GuiResponse::finished();
						}
						else
						{
							return GuiResponse::notUsed();
						}

					case GuiEvent::MOUSE_MOVE:
						if (!inWidget)
							widgetState = onDrag(event) ? NOTHING : DOWN_AWAY;

						return GuiResponse::used();
				}
				break;

			case DOWN_AWAY:
				switch (event.eventType)
				{
					case GuiEvent::MOUSE_LEFT_BUTTON_DOWN:
						return GuiResponse::used();

					case GuiEvent::MOUSE_LEFT_BUTTON_UP:
						widgetState = NOTHING;
						onUp(event);

						if (inWidget)
						{
							onClick(event);
							return GuiResponse::used();
						}
						else
						{
							return GuiResponse::notUsed();
						}

					case GuiEvent::MOUSE_MOVE:
						widgetState = inWidget ? DOWN_OVER : DOWN_AWAY;
						return GuiResponse::used();
				}
		}
		return GuiResponse::notUsed();
	}

	// Ignores events while disabled and hands mouse events to the mouse handler.
	GuiResponse Widget::process(const GuiEvent& event)
	{
		if (!isEnabled())
			return GuiResponse::notUsed();
		if (event.eventType >= UIEvent::MOUSE_RIGHT_BUTTON_DOWN && event.eventType <= UIEvent::MOUSE_IDLE)
			return processMouse(event);
		return GuiResponse::notUsed();
	}

	void VerbWidget::onClick(const GuiEvent& event)
	{
		if (verb && verb->isEnabled())
			verb->doIt(event.iDataState);
	}

	Widget::Widget() : widgetState(Widget::NOTHING)
	{
		setGuiSize(G3D::Vector2(100.0f, 24.0f));
	}

	VerbWidget::VerbWidget(Verb* verb) : verb(verb) {}

	bool VerbWidget::isEnabled()
	{
		return Widget::isEnabled() && verb && verb->isEnabled();
	}

	VerbWidget::~VerbWidget() {}

	// Draws the widget rectangle, colored by its hover or pressed state.
	void Widget::render2d(Adorn* adorn)
	{
		if (isVisible())
		{
			if (widgetState == Widget::HOVER || widgetState == Widget::DOWN_AWAY)
			{
				adorn->rect2d(getMyRect2D(), G3D::Color3::gray());
			}
			else if (widgetState == Widget::DOWN_OVER)
			{
				adorn->rect2d(getMyRect2D(), G3D::Color3::yellow());
			}

			label2d(adorn, getTitle(), isEnabled() ? getFontColor() : disabledFill(),
			    G3D::Color4(0.5f, 0.5f, 0.5f, 0.25f), Adorn::XALIGN_LEFT);
		}
	}

	MenuItem::MenuItem(Verb* verb, const std::string& title) : VerbWidget(verb)
	{
		setName(title);
		setGuiSize(G3D::Vector2(200.0f, 24.0f));
	}

	bool MenuItem::canLoseFocus()
	{
		return true;
	}

	// Draws the highlight, the title (marked x when checked) and the right-aligned accelerator.
	void MenuItem::render2d(Adorn* adorn)
	{
		if (widgetState == HOVER || widgetState == DOWN_OVER)
			adorn->rect2d(getMyRect2D(), GuiItem::menuSelect());

		bool enabled = isEnabled();
		const G3D::Color4& fontColor = isEnabled() ? GuiItem::menuEnabledFill() : GuiItem::menuDisabledFill();
		label2d(adorn, (getVerb() && getVerb()->isChecked()) ? "x " + getTitle() : getTitle(), fontColor,
		    G3D::Color4::clear(), Adorn::XALIGN_LEFT);

		if (accelerator.size() > 0)
			label2d(adorn, accelerator, isEnabled() ? GuiItem::menuEnabledFill() : GuiItem::menuDisabledFill(),
			    G3D::Color4::clear(), Adorn::XALIGN_RIGHT);
	}

	inline const Name& Verb::getName() const
	{
		return name;
	}

	// Tracks whether the bound key is held from key down and up events, then handles the event as a widget.
	GuiResponse KeyButton::process(const GuiEvent& event)
	{
		if (event.eventType == UIEvent::KEY_DOWN && event.key == keyCode)
			keyIsDown = true;
		if (event.eventType == UIEvent::KEY_UP && event.key == keyCode)
			keyIsDown = false;
		return Widget::process(event);
	}

	void KeyButton::onDown(const UIEvent& event)
	{
		event.userInput->setKeyState(keyCode, true);
	}

	void KeyButton::onUp(const UIEvent& event)
	{
		event.userInput->setKeyState(keyCode, false);
	}

	void ImageKeyButton::render2d(Adorn* adorn)
	{
		if (isVisible())
			imageDraw.render2d(adorn, isEnabled(), getMyRect(), keyIsDown ? Widget::DOWN_OVER : widgetState);
	}

	void ImageWidget::render2d(Adorn* adorn)
	{
		if (isVisible())
			guiImageDraw.render2d(adorn, isEnabled(), getMyRect(), Widget::NOTHING);
	}

	void ImageButton::render2d(Adorn* adorn)
	{
		if (isVisible())
			guiImageDraw.render2d(adorn, isEnabled(), getMyRect(), widgetState);
	}

	KeyButton::KeyButton(const std::string& name, SDLKey keyCode) : keyCode(keyCode), keyIsDown(false)
	{
		setName(name);
	}

	ImageWidget::ImageWidget(Adorn* adorn, const std::string& name) : guiImageDraw(adorn, name)
	{
		setName(name);
	}

	G3D::Vector2 ImageWidget::getSize() const
	{
		return guiImageDraw.getImageSize();
	}

	ImageButton::ImageButton(Adorn* adorn, Verb* verb, const std::string& title)
	    : VerbWidget(verb),
	      guiImageDraw(adorn, verb->getName().toString())
	{
		setName(title);
	}

	G3D::Vector2 ImageButton::getSize() const
	{
		return guiImageDraw.getImageSize();
	}

	ImageKeyButton::ImageKeyButton(Adorn* adorn, const std::string& name, SDLKey keyCode)
	    : KeyButton(name, keyCode),
	      imageDraw(adorn, name)
	{
	}

	G3D::Vector2 ImageKeyButton::getSize() const
	{
		return imageDraw.getImageSize();
	}

	bool ArrowButton::isEnabled()
	{
		return dataModel->create<RunService>()->getRunState() == RS_RUNNING;
	}

	bool ArrowPanel::isVisible() const
	{
		return dataModel->getWorkspace()->getControllersUsed().hasController(controller);
	}

	// Builds the titled on-screen arrow pad, with side panels of buttons bound to the four given keys.
	void ArrowPanel::init(Adorn* adorn, const std::string& title, const std::string& up, const std::string& down,
	    const std::string& left, const std::string& right, SDLKey upKey, SDLKey downKey, SDLKey leftKey,
	    SDLKey rightKey)
	{
		boost::shared_ptr<TopMenuBar> leftPanel =
		    Creatable<Instance>::create<TopMenuBar>("LeftPanel", Layout::VERTICAL);
		leftPanel->addGuiItem(Creatable<Instance>::create<ImageWidget>(adorn, title));
		leftPanel->addGuiItem(Creatable<Instance>::create<ArrowButton>(adorn, left, leftKey, controller, dataModel));

		boost::shared_ptr<TopMenuBar> forwardBackPanel =
		    Creatable<Instance>::create<TopMenuBar>("ForwardBackPanel", Layout::VERTICAL);
		forwardBackPanel->addGuiItem(Creatable<Instance>::create<ArrowButton>(adorn, up, upKey, controller, dataModel));
		forwardBackPanel->addGuiItem(
		    Creatable<Instance>::create<ArrowButton>(adorn, down, downKey, controller, dataModel));

		boost::shared_ptr<TopMenuBar> rightPanel = Creatable<Instance>::create<TopMenuBar>(right, Layout::VERTICAL);
		rightPanel->addGuiItem(Creatable<Instance>::create<MenuSpacer>(32.0f, 32.0f));
		rightPanel->addGuiItem(Creatable<Instance>::create<ArrowButton>(adorn, right, rightKey, controller, dataModel));

		addGuiItem(leftPanel);
		addGuiItem(forwardBackPanel);
		addGuiItem(rightPanel);
	}

	// Returns the menu size, or zero when the panel is hidden.
	G3D::Vector2 ArrowPanel::getSize() const
	{
		if (isVisible())
			return TopMenuBar::getSize();
		else
			return G3D::Vector2::zero();
	}

	ArrowButton::ArrowButton(
	    Adorn* adorn, const std::string& name, SDLKey key, Controller::ControllerType controller, DataModel* dataModel)
	    : ImageKeyButton(adorn, name, key),
	      dataModel(dataModel),
	      controller(controller)
	{
	}

	// Builds the arrow panel with key labels and key codes that match the given controller type.
	ArrowPanel::ArrowPanel(Adorn* adorn, DataModel* model, Controller::ControllerType type)
	    : TopMenuBar("ArrowPanel", Layout::HORIZONTAL, false)
	{
		dataModel = model;
		controller = type;
		switch (type)
		{
		case Controller::PLAYER_CONTROLLER:
			init(
			    adorn, "Character", "W_key", "S_key", "A_key", "D_key", SDLK_w, SDLK_s, SDLK_a, SDLK_d);
			break;
		case Controller::PRIMARY_CONTROLLER:
			init(
			    adorn, "Controller1", "U_key", "J_key", "H_key", "K_key", SDLK_u, SDLK_j, SDLK_h, SDLK_k);
			break;
		case Controller::SECONDARY_CONTROLLER:
			init(
			    adorn, "Controller2", "W_key", "S_key", "A_key", "D_key", SDLK_w, SDLK_s, SDLK_a, SDLK_d);
			break;
		}
	}

	UnifiedWidget::UnifiedWidget()
	{
		init();
	}

	EquationDisplay::EquationDisplay(const std::string& name, const std::string& equation)
	    : TextDisplay(name, name),
	      equation(equation)
	{
	}

	bool ChatButton::isVisible() const
	{
		Network::Players* players = ServiceProvider::find<Network::Players>(this);
		return players && players->getLocalPlayer() && Network::Players::clientIsPresent(this, true);
	}

	// On left click, plays a click sound and sends the chat option as a /sc safe-chat command.
	GuiResponse ChatWidget::process(const GuiEvent& event)
	{
		if (isVisible() && event.eventType >= UIEvent::MOUSE_RIGHT_BUTTON_DOWN &&
		    event.eventType <= UIEvent::MOUSE_IDLE && event.eventType == UIEvent::MOUSE_LEFT_BUTTON_UP &&
		    getMyRect().pointInRect(event.mousePosition))
		{
			if (Network::Players* players = ServiceProvider::find<Network::Players>(this))
			{
				ServiceProvider::create<Soundscape::SoundService>(this)->playSound(CLICK_SOUND);
				std::string message = "/sc " + code; // a named temporary, then copied into the by-value argument
				players->chat(message);
				return GuiResponse::finished();
			}
		}
		return UnifiedWidget::process(event);
	}

	// Returns the label followed by the equation evaluated against the root, if the root can evaluate.
	std::string EquationDisplay::getLabel() const
	{
		if (const Evaluator* evaluator = dynamic_cast<const Evaluator*>(this ? getRootAncestor() : (const Instance*)0))
		{
			std::string value = evaluator->evaluate(equation);
			return label + " " + value;
		}
		return label;
	}

	inline UnifiedWidget::MenuState UnifiedWidget::getMenuState() const
	{
		return menuState;
	}

	// Draws the image that matches the widget's current menu state.
	void UnifiedImageWidget::render2dMe(Adorn* adorn)
	{
		if (isVisible())
		{
			Widget::WidgetState state;
			switch (getMenuState())
			{
			case HOVER:
				state = Widget::HOVER;
				break;
			case SHOWN_APPEARING:
			case SHOWN:
				state = Widget::DOWN_OVER;
				break;
			default:
				state = Widget::NOTHING;
				break;
			}
			guiImageDraw.render2d(adorn, true, getMyRect(), state);
		}
	}

	void ChatWidget::onMenuStateChanged()
	{
		if (getMenuState() == HOVER)
			setMenuState(SHOWN);
	}

	ChatWidget::ChatWidget(const std::string& title, std::string code)
	{
		setName(title);
		this->code = code;
	}

	void GuiItem::addGuiItem(boost::shared_ptr<GuiItem> item)
	{
		item->setParent(this);
	}

	RelativePanel::RelativePanel(const Layout& layout)
	{
		init(layout);
	}

	PercentPanel::PercentPanel(Rect::Location xLoc, Rect::Location yLoc, const G3D::Vector2 pos)
	    : TopMenuBar(), xLocation(xLoc), yLocation(yLoc), position(pos)
	{
	}

	UnifiedImageWidget::UnifiedImageWidget(Adorn* adorn, const std::string& name) : guiImageDraw(adorn, name) {}

	G3D::Vector2 UnifiedImageWidget::getSize() const
	{
		return guiImageDraw.getImageSize();
	}

	ChatButton::ChatButton(Adorn* adorn, const std::string& name) : UnifiedImageWidget(adorn, name) {}

	inline Verb* GuiBuilder::getVerb(const std::string& name)
	{
		return workspace->getVerb(name);
	}

	// Builds the control HUD on the right with the arrow panel for the primary controller.
	boost::shared_ptr<TopMenuBar> GuiBuilder::buildControlHud(Adorn* adorn, int yOffset)
	{
		Layout panelLayout;
		panelLayout.offset.y = yOffset;
		panelLayout.xLocation = Rect::RIGHT;
		panelLayout.yLocation = Rect::TOP;
		panelLayout.layoutStyle = Layout::VERTICAL;
		boost::shared_ptr<RelativePanel> panel = Creatable<Instance>::create<RelativePanel>(panelLayout);
		panel->setName("ControlHud");

		panel->addGuiItem(Creatable<Instance>::create<ArrowPanel>(adorn, dataModel, Controller::PRIMARY_CONTROLLER));
		panel->addGuiItem(Creatable<Instance>::create<MenuSpacer>(5.0f, 5.0f));
		panel->addGuiItem(Creatable<Instance>::create<ArrowPanel>(adorn, dataModel, Controller::SECONDARY_CONTROLLER));

		return panel;
	}

	// Builds the main menu with play, toolbox, fullscreen, help, exit and related items.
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

	// Adds first person, report abuse and camera tilt and zoom buttons to the palette.
	void GuiBuilder::buildRightPaletteItems(Adorn* adorn, boost::shared_ptr<TopMenuBar> palette)
	{
		palette->addGuiItem(
		    Creatable<Instance>::create<ImageButton>(adorn, getVerb("FirstPersonIndicator"), "FirstPersonIndicator"));
		palette->addGuiItem(Creatable<Instance>::create<ImageButton>(adorn, getVerb("ReportAbuse"), "ReportAbuse"));

		boost::shared_ptr<TopMenuBar> left = Creatable<Instance>::create<TopMenuBar>("CameraLeft", Layout::VERTICAL);
		left->addGuiItem(Creatable<Instance>::create<ImageButton>(adorn, getVerb("CameraTiltUp"), "Tilt Up"));
		left->addGuiItem(Creatable<Instance>::create<ImageButton>(adorn, getVerb("CameraTiltDown"), "Tilt Down"));

		boost::shared_ptr<TopMenuBar> right = Creatable<Instance>::create<TopMenuBar>("CameraRight", Layout::VERTICAL);
		right->addGuiItem(Creatable<Instance>::create<ImageButton>(adorn, getVerb("CameraZoomIn"), "Zoom In"));
		right->addGuiItem(Creatable<Instance>::create<ImageButton>(adorn, getVerb("CameraZoomOut"), "Zoom Out"));

		boost::shared_ptr<TopMenuBar> camera =
		    Creatable<Instance>::create<TopMenuBar>("CameraPanel", Layout::HORIZONTAL);
		camera->addGuiItem(left);
		camera->addGuiItem(right);
		palette->addGuiItem(camera);
	}

	// Builds the chat output panel in the top left.
	boost::shared_ptr<TopMenuBar> GuiBuilder::buildChatHud()
	{
		Layout panelLayout;
		panelLayout.offset.x = 25;
		panelLayout.offset.y = 100;
		panelLayout.xLocation = Rect::LEFT;
		panelLayout.yLocation = Rect::TOP;
		panelLayout.layoutStyle = Layout::VERTICAL;
		boost::shared_ptr<RelativePanel> panel = Creatable<Instance>::create<RelativePanel>(panelLayout);
		panel->setName("ChatHud");

		panel->addGuiItem(Creatable<Instance>::create<ChatOutput>());

		return panel;
	}

	// Recursively adds a button for each safe-chat option, encoding its index path as the code.
	void GuiBuilder::buildChatMenu(
	    ChatOption* parentOption, std::string parentCode, boost::shared_ptr<UnifiedWidget> parentGui)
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

	// Builds the Chat button and its safe-chat menu in the bottom left.
	boost::shared_ptr<TopMenuBar> GuiBuilder::buildChatMenu(Adorn* adorn)
	{
		boost::shared_ptr<PercentPanel> panel =
		    Creatable<Instance>::create<PercentPanel>(Rect::LEFT, Rect::BOTTOM, G3D::Vector2(2.0f, 26.0f));
		panel->setName("ChatMenuPanel");

		boost::shared_ptr<ChatButton> button = Creatable<Instance>::create<ChatButton>(adorn, "Chat");
		panel->addGuiItem(button);

		ChatOption* chatRoot = SafeChat::singleton().getChatRoot();
		std::string code = "";
		buildChatMenu(chatRoot, code, button);

		return panel;
	}

	// Builds the score HUD panel in the top right.
	boost::shared_ptr<TopMenuBar> GuiBuilder::buildScoreHud()
	{
		Layout panelLayout;
		panelLayout.offset.x = 10;
		panelLayout.offset.y = 10;
		panelLayout.xLocation = Rect::RIGHT;
		panelLayout.yLocation = Rect::TOP;
		panelLayout.layoutStyle = Layout::VERTICAL;
		boost::shared_ptr<RelativePanel> panel = Creatable<Instance>::create<RelativePanel>(panelLayout);
		panel->setName("ScoreHud");

		panel->addGuiItem(Creatable<Instance>::create<ScoreHud>(dataModel));

		return panel;
	}

	// Builds the health HUD panel on the right side.
	boost::shared_ptr<TopMenuBar> GuiBuilder::buildHealthHud()
	{
		Layout panelLayout;
		panelLayout.offset.x = 60;
		panelLayout.offset.y = 200;
		panelLayout.xLocation = Rect::RIGHT;
		panelLayout.yLocation = Rect::TOP;
		panelLayout.layoutStyle = Layout::VERTICAL;
		boost::shared_ptr<RelativePanel> panel = Creatable<Instance>::create<RelativePanel>(panelLayout);
		panel->setName("HealthHud");

		panel->addGuiItem(Creatable<Instance>::create<HealthHud>());

		return panel;
	}

	// Builds the bottom right palette of buttons.
	boost::shared_ptr<TopMenuBar> GuiBuilder::buildRightPalette(Adorn* adorn)
	{
		Layout panelLayout;
		panelLayout.xLocation = Rect::RIGHT;
		panelLayout.yLocation = Rect::BOTTOM;
		panelLayout.layoutStyle = Layout::VERTICAL;
		boost::shared_ptr<RelativePanel> panel = Creatable<Instance>::create<RelativePanel>(panelLayout);
		panel->setName("RightPalette");

		buildRightPaletteItems(adorn, panel);

		return panel;
	}

	// Builds the first statistics overlay in the bottom left.
	boost::shared_ptr<TopMenuBar> GuiBuilder::buildStatsHud1()
	{
		Layout layout;
		layout.xLocation = Rect::LEFT;
		layout.yLocation = Rect::BOTTOM;
		layout.offset.x = 50;
		layout.offset.y = 40;
		layout.layoutStyle = Layout::VERTICAL;
		layout.backdropColor = GuiItem::translucentBackdrop();
		boost::shared_ptr<RelativePanel> panel = Creatable<Instance>::create<RelativePanel>(layout);
		panel->setName("StatsHud1");

		panel->addGuiItem(Creatable<Instance>::create<TextDisplay>("", "----- World ----"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("Primitives    : ", "numPrimitives"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("Joints        : ", "numJoints"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("Contacts      : ", "numContacts"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("Tree          : ", "maxTreeDepth"));
		panel->addGuiItem(Creatable<Instance>::create<TextDisplay>("", "----- Timing -----"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("FPS           : ", "FPS"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("SimCpu        : ", "SimCpu"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("GfxCpu        : ", "GfxCpu"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("UiCpu         : ", "UiCpu"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("IdleCpu       : ", "IdleCpu"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("Gfx           : ", "GfxTime"));
		panel->addGuiItem(Creatable<Instance>::create<TextDisplay>("", "----- Graphics ----"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("Mode          : ", "graphicsMode"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("Video Memory  : ", "videoMemory"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("Shadows:      : ", "Shadows"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("Anti-Aliasing : ", "antiAliasing"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("Bevels        : ", "bevels"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("FrameId       : ", "drawId"));
		panel->addGuiItem(Creatable<Instance>::create<TextDisplay>("", "----- Throttles ----"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("eThrottle %   : ", "eThrottle"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("FRM           : ", "FRM"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("Particles     : ", "Particles"));

		for (size_t i = 0; i < panel->numChildren(); ++i)
		{
			boost::shared_ptr<TextDisplay> text = shared_from_dynamic_cast<TextDisplay>(panel->getChild(i));
			text->setFontSize(14);
			text->setFontColor(G3D::Color4(G3D::Color3::purple(), 1.0f));
			text->setBorderColor(G3D::Color4::clear());
			text->setGuiSize(G3D::Vector2(310.0f, 22.0f));
		}
		panel->setVisible(false);

		return panel;
	}

	// Builds the second statistics overlay in the bottom right.
	boost::shared_ptr<TopMenuBar> GuiBuilder::buildStatsHud2()
	{
		Layout layout;
		layout.xLocation = Rect::RIGHT;
		layout.yLocation = Rect::BOTTOM;
		layout.offset.x = 50;
		layout.offset.y = 40;
		layout.layoutStyle = Layout::VERTICAL;
		layout.backdropColor = GuiItem::translucentBackdrop();
		boost::shared_ptr<RelativePanel> panel = Creatable<Instance>::create<RelativePanel>(layout);
		panel->setName("StatsHud2");

		panel->addGuiItem(Creatable<Instance>::create<TextDisplay>("", "----- Contacts ----"));
		panel->addGuiItem(
		    Creatable<Instance>::create<EquationDisplay>("CtctStageCtcts: ", "numContactsInCollisionStage"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("SteppingCtcts : ", "numSteppingContacts"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("TouchingCtcts : ", "numTouchingContacts"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("% Pair Hit    : ", "contactPairHitRatio"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("% Feature Hit : ", "contactFeatureHitRatio"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("# link(p)     : ", "numLinkCalls"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("sH Nodes Out  : ", "numHashNodes"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("sH Max Bucket : ", "maxBucketSize"));
		panel->addGuiItem(Creatable<Instance>::create<TextDisplay>("", "----- Kernel ----"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("Solver Iteratn: ", "solverIterations"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("Matrix Size   : ", "matrixSize"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("Bodies        : ", "numBodies"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("Leaves        : ", "numLeafBodies"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("grpJobs       : ", "numGroupJobs"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("projJobs      : ", "numProjectileJobs"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("Constraints   : ", "numConstraints"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("Points        : ", "numPoints"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("% Active CC's : ", "percentConnectorsActive"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("Energy B      : ", "energyBody"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("Energy C      : ", "energyConnector"));
		panel->addGuiItem(Creatable<Instance>::create<EquationDisplay>("Energy T      : ", "energyTotal"));

		for (size_t i = 0; i < panel->numChildren(); ++i)
		{
			boost::shared_ptr<TextDisplay> text = shared_from_dynamic_cast<TextDisplay>(panel->getChild(i));
			text->setFontSize(14);
			text->setFontColor(G3D::Color4(G3D::Color3::purple(), 1.0f));
			text->setBorderColor(G3D::Color4::clear());
			text->setGuiSize(G3D::Vector2(260.0f, 22.0f));
		}
		panel->setVisible(false);

		return panel;
	}

	// Adds all HUD panels and menus to the data model's GUI root.
	void GuiBuilder::buildGui(Adorn* adorn, DataModel* model, Workspace* world)
	{
		dataModel = model;
		workspace = world;

		dataModel->getGuiRoot()->addGuiItem(buildStatsHud1());
		dataModel->getGuiRoot()->addGuiItem(buildStatsHud2());
		dataModel->getGuiRoot()->addGuiItem(buildChatHud());
		dataModel->getGuiRoot()->addGuiItem(buildChatMenu(adorn));
		dataModel->getGuiRoot()->addGuiItem(buildScoreHud());
		dataModel->getGuiRoot()->addGuiItem(buildHealthHud());
		dataModel->getGuiRoot()->addGuiItem(buildMenu());
		dataModel->getGuiRoot()->addGuiItem(buildRightPalette(adorn));
		dataModel->getGuiRoot()->addGuiItem(buildControlHud(adorn, 20));
	}

	MenuSpacer::MenuSpacer(float a, float b)
	{
		setGuiSize(G3D::Vector2(a, b));
	}

	// Draws each chat line, user name then message, stacked upward from the panel's bottom.
	void ChatOutput::render2d(Adorn* adorn)
	{
		Rect rect = getMyRect();
		G3D::Vector2 position = rect.low;
		position.y -= fifo.size() * 12;

		for (size_t i = 0; i < fifo.size(); ++i)
		{
			std::string user = fifo[i]->user + "; ";
			G3D::Vector2 userSize = adorn->get2DStringBounds(user, 12, Adorn::PROPORTIONAL_SPACING);
			G3D::Vector2 messageSize = adorn->get2DStringBounds(fifo[i]->message, 12, Adorn::PROPORTIONAL_SPACING);
			float width = std::max(userSize.x + 4.0f, 20.0f);
			float lineWidth = width + messageSize.x;

			G3D::Vector2 low(position.x - 2.0f, position.y + 1.0f);
			G3D::Vector2 high(position.x + lineWidth + 2.0f, position.y + userSize.y - 1.0f);
			Rect backdrop(low, high);
			adorn->rect2d(backdrop.toRect2D(), GuiItem::translucentBackdrop());

			G3D::Color3 messageColor = G3D::Color3::white();
			if (fifo[i]->profane)
				messageColor = G3D::Color3::red();

			adorn->drawFont2D(user, position, 12, G3D::Color4(fifo[i]->userColor, 1.0f), G3D::Color4::clear(),
			    Adorn::XALIGN_LEFT, Adorn::YALIGN_TOP, Adorn::PROPORTIONAL_SPACING);
			adorn->drawFont2D(fifo[i]->message, G3D::Vector2(position.x + width, position.y), 12,
			    G3D::Color4(messageColor, 1.0f), G3D::Color4::clear(), Adorn::XALIGN_LEFT, Adorn::YALIGN_TOP,
			    Adorn::PROPORTIONAL_SPACING);

			position.y += 14.0f;
		}
	}

	// Splits a chat message into words and handles slash commands such as safe chat.
	bool ChatOutput::ParseCommand(Network::ChatMessage chat)
	{
		std::vector<std::string> parts;
		boost::char_separator<char> separator(" -_/,");
		boost::tokenizer<boost::char_separator<char> > tokens(chat.message, separator);
		for (boost::tokenizer<boost::char_separator<char> >::iterator it = tokens.begin(); it != tokens.end(); ++it)
			parts.push_back(*it);

		if (parts.size() == 0)
			return false;

		boost::algorithm::to_lower(parts[0]);
		if (parts[0] == "sc")
		{
			std::string message = SafeChat::singleton().getMessage(parts);
			ChatLine* line = new ChatLine(chat.source.get(), message, time + 60.0f);
			fifo.push_back(line);
			return true;
		}

		return false;
	}

	ChatOutput::ChatOutput() : runService(NULL), players(NULL), time(0.0f) {}

	// Deletes the oldest chat line.
	void ChatOutput::removeOldest()
	{
		ChatLine* line = fifo.front();
		fifo.pop_front();
		delete line;
	}

	// Returns true if the oldest line has passed its expiry time.
	bool ChatOutput::frontIsOld()
	{
		if (fifo.empty())
			return false;
		ChatLine* line = fifo.front();
		return line->dieTime < time;
	}

	// Advances the chat clock each heartbeat and drops expired lines.
	inline void ChatOutput::onEvent(const RunService*, Heartbeat event)
	{
		time += event.step;
		while (frontIsOld())
			removeOldest();
	}

	ChatOutput::~ChatOutput()
	{
		while (!fifo.empty())
			removeOldest();
	}

	// Moves the heartbeat and chat message connections to the new service provider.
	void ChatOutput::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		Notifier<RunService, Heartbeat>::disconnect(runService, this);
		Notifier<Network::Players, Network::ChatMessage>::disconnect(players, this);

		runService = ServiceProvider::create<RunService>(newProvider);
		players = ServiceProvider::create<Network::Players>(newProvider);

		Notifier<RunService, Heartbeat>::connect(runService, this);
		Notifier<Network::Players, Network::ChatMessage>::connect(players, this);
	}

	unsigned int stringHash(const std::string&);

	// Stores the message and expiry and picks the name colour from the player's team.
	ChatLine::ChatLine(Network::Player* player, const std::string& text, float expiry)
	    : message(text),
	      dieTime(expiry),
	      profane(false)
	{
		user = player->getName();
		Teams* teams = ServiceProvider::find<Teams>(player);
		if (teams && teams->isTeamGame())
		{
			if (!player->getNeutral())
			{
				Team* team = teams->getTeamFromPlayer(player);
				userColor = team ? team->getTeamColor().color3() : G3D::Color3::black();
			}
			else
				userColor = G3D::Color3::white();
		}
		else
			userColor = Color::colorFromIndex8(stringHash(user) % 8);
	}

	// Trims the log, handles slash commands and adds the incoming message as a chat line.
	void ChatOutput::onEvent(const Network::Players*, Network::ChatMessage event)
	{
		while (fifo.size() > (size_t)GameSettings::singleton().chatScrollLength)
			removeOldest();

		if (event.message.size() > 0 && event.message[0] == '/')
		{
			if (ParseCommand(event) == true)
				return;
		}

		Network::Player* localPlayer = players->getLocalPlayer();
		if (localPlayer && localPlayer->getSuperSafeChat())
			return;

		bool profane = filter.ContainsProfanity(event.message);
		if (localPlayer && event.source.get() != localPlayer && profane)
			return;

		ChatLine* line = new ChatLine(event.source.get(), event.message, time + 60.0f);
		line->profane = false;
		fifo.push_back(line);
	}
}
