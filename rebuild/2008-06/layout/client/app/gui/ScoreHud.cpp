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
}

#include "gui/HealthHud.h"
#include "v8datamodel/Visit.h"
#include "humanoid/Humanoid.h"

namespace RBX
{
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
}

// thiscall helper at 0x452b40, declared per the fixed convention.
// INFERRED: the return type is a pointer-sized value.

#include "gui/Widget.h"

namespace RBX
{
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
}

#include "gui/WidgetMenuItem.h"

namespace RBX
{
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
}

#include "gui/ArrowPanel.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"

namespace RBX
{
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
}
