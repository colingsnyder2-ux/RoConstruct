// ScoreHud.cpp
// ScoreHud, HealthHud, ChatOutput, GuiBuilder widgets, Players service, and AdornRbxGfx.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "gui/ScoreHud.h"
#include "v8datamodel/LocalBackpack.h"
#include "v8datamodel/Value.h"
#include "v8datamodel/Teams.h"
#include "util/Color.h"
#include "script/LuaArguments.h"
#include "v8tree/ServiceFind.h"
#include "v8datamodel/Visit.h"
#include "humanoid/Humanoid.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "Network/Client.h"
#include "util/Sound.h"
#include "gui/GuiBuilder.h"
#include "v8datamodel/GameSettings.h"
#include "util/Region2.h"
#include "util/Streaming.h"
#include "Network/Server.h"
#include "Network/PacketIds.h"
#include "v8tree/PropertyChanged.h"
#include "v8datamodel/Lighting.h"
#include "v8datamodel/BodyMovers.h"
#include "script/ScriptContext.h"
#include "v8datamodel/ClickDetector.h"
#include "util/GuidItemRegistry.h"
#include "Network/CrashReporter.h"
#include "Network/NetworkSettings.h"
#include "RbxGraphics/AdornRbxGfx.h"
#include "OgreRbx/VisualEngine.h"
#include "OgreRbx/VRbxFont.h"
#include <OgreViewport.h>
#include "OgreRbx/RbxSceneNode.h"
#include "OgreRbx/RbxEntity.h"
#include "OgreRbx/RbxSubEntity.h"
#include <OgreSceneManager.h>
#include <OgreParticleEmitter.h>
#include <OgreTextureManager.h>
#include <OgreMaterialManager.h>
#include <OgreManualObject.h>
#include <OgreMeshManager.h>
#include <OgreStringConverter.h>
#include "OgreRbx/RbxAdornState.h"
#include "CRobloxView.h"
#include "OgreRbx/TwoDManager.h"
#include <OgreParticleSystemManager.h>
#include <OgreLogManager.h>
#include "util/IndexBox.h"
#include "AppDraw/HitTest.h"
#include "G3D/CollisionDetection.h"
#include "G3D/Capsule.h"
#include "AppDraw/Textures.h"
#include "v8world/Joint.h"
#include "v8world/ContactManager.h"
#include "v8world/SleepStage.h"
#include "v8datamodel/DebugSettings.h"
#include "v8kernel/Kernel.h"
#include "v8world/SpatialHash.h"
#include "v8world/SimJobStage.h"
#include "v8world/ClumpStage.h"
#include "v8world/JointStage.h"
#include <intrin.h>
#include "v8world/Ball.h"
#include "v8world/Block.h"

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
		virtual void render2d(Adorn*);                               // slot 24, 0064edb0
	};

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

	namespace Network
	{
		// Sends a chat message from the local player to everyone.
		void Players::chat(std::string message)
		{
			if (!localPlayer)
				throw std::runtime_error("No local Player to chat from");

			RakNet::BitStream bitStream;
			bitStream << static_cast<unsigned char>(ID_CHAT_ALL);

			Guid::Data data;
			localPlayer->getGuid().extract(data);

			bitStream << data.scope->toString();
			bitStream << data.index;
			bitStream << message;

			peer->Send(&bitStream, HIGH_PRIORITY, RELIABLE, 2, UNASSIGNED_SYSTEM_ADDRESS, true);

			ChatMessage event(message.c_str(), localPlayer);
			Notifier<Players, ChatMessage>::raise(event);
		}
	}
}

template <class Class>
class PluginInterfaceAdapter : public PluginInterface
{
private:
	Class* c;

protected:
	PluginInterfaceAdapter(Class* c) : PluginInterface(), c(c) {}

public:
	virtual PluginReceiveResult OnReceive(RakPeerInterface* peer, Packet* packet);
};

// Forwards to the owner, then maps the bool to a RakNet result.
template <class Class>
PluginReceiveResult PluginInterfaceAdapter<Class>::OnReceive(RakPeerInterface* peer, Packet* packet)
{
	return c->OnReceive(peer, packet) ? RR_CONTINUE_PROCESSING : RR_STOP_PROCESSING_AND_DEALLOCATE;
}

namespace RBX
{
	namespace Network
	{
		char sPlayers[] = "Players";
	}
}

using namespace RBX;
using namespace RBX::Network;

// ReportAbuse and SetAbuseReportUrl require security level 4, which FunctionDescriptor::Security does not name.
static Reflection::PropDescriptor<Players, int> propPlayerCount(
    "NumPlayers", "Data", &Players::numPlayers, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Players, int> propPlayerMaxCount(
    "MaxPlayers", "Data", &Players::getMaxPlayers, &Players::setMaxPlayers, Reflection::PropertyDescriptor::STANDARD);
Reflection::RefPropDescriptor<Players, Player> Players::propLocalPlayer(
    "LocalPlayer", "Data", &Players::getLocalPlayer, NULL, Reflection::PropertyDescriptor::STANDARD);
static Reflection::BoundFuncDesc<Players, boost::shared_ptr<Instance>(int), 1> func_GetPlayerByID(
    &Players::getPlayerByID, "GetPlayerByID", "userID", Reflection::FunctionDescriptor::AnyCaller);
static Reflection::BoundFuncDesc<Players, void(std::string), 1> funcChat(
    &Players::chat, "Chat", "message", Reflection::FunctionDescriptor::AnyCaller);
static Reflection::BoundFuncDesc<Players, void(boost::shared_ptr<Instance>, std::string), 2> funcReportAbuse(
    &Players::reportAbuse, "ReportAbuse", "player", "message",
    static_cast<Reflection::FunctionDescriptor::Security>(4));
static Reflection::BoundFuncDesc<Players, boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >(void), 0>
    func_players(&Players::getPlayers, "players", Reflection::FunctionDescriptor::NeedTrustedCaller);
static Reflection::BoundFuncDesc<Players, boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >(void), 0>
    func_GetPlayers(&Players::getPlayers, "GetPlayers", Reflection::FunctionDescriptor::NeedTrustedCaller);
static Reflection::BoundFuncDesc<Players, boost::shared_ptr<Instance>(int), 1> func_createLocalPlayer(
    &Players::createLocalPlayer, "CreateLocalPlayer", "userId", Reflection::FunctionDescriptor::AnyCaller);
static Reflection::BoundFuncDesc<Players, void(std::string), 1> func_setAbuseReportUrl(
    &Players::setAbuseReportUrl, "SetAbuseReportUrl", "url", static_cast<Reflection::FunctionDescriptor::Security>(4));
static Reflection::BoundFuncDesc<Players, boost::shared_ptr<Instance>(boost::shared_ptr<Instance>), 1>
    func_playerFromCharacterOld(&Players::playerFromCharacter, "playerFromCharacter", "character",
        Reflection::FunctionDescriptor::NeedTrustedCaller);
static Reflection::BoundFuncDesc<Players, boost::shared_ptr<Instance>(boost::shared_ptr<Instance>), 1>
    func_playerFromCharacter(&Players::playerFromCharacter, "GetPlayerFromCharacter", "character",
        Reflection::FunctionDescriptor::NeedTrustedCaller);
static Reflection::SignalDesc<Players, void(boost::shared_ptr<Instance>)> event_PlayerAdded("PlayerAdded", "player");
static Reflection::SignalDesc<Players, void(boost::shared_ptr<Instance>)> event_PlayerRemoving(
    "PlayerRemoving", "player");

namespace RBX
{
	namespace Network
	{
		class Players::Plugin : public PluginInterfaceAdapter<Players>
		{
		public:
			Plugin(Players* players) : PluginInterfaceAdapter<Players>(players) {}
		};

		Players::Players() : players(std::vector<boost::shared_ptr<Instance> >()), peer(NULL), maxPlayers(12)
		{
			setName("Players");
			plugin.reset(new Plugin(this));
		}

		// Detaches the network plugin.
		Players::~Players()
		{
			if (peer)
				peer->DetachPlugin(plugin.get());

			peer = NULL;
		}

		bool Players::clientIsPresent(const Instance* context, bool testInDatamodel)
		{
			return Client::clientIsPresent(context, testInDatamodel);
		}

		bool Players::serverIsPresent(const Instance* context, bool testInDatamodel)
		{
			return Server::serverIsPresent(context, testInDatamodel);
		}

		bool Players::frontendProcessing(const Instance* context, bool testInDatamodel)
		{
			const ServiceProvider* sp = ServiceProvider::findServiceProvider(context);
			return sp && !Server::serverIsPresent(context, testInDatamodel);
		}

		bool Players::backendProcessing(const Instance* context, bool testInDatamodel)
		{
			const ServiceProvider* sp = ServiceProvider::findServiceProvider(context);
			return sp && !Client::clientIsPresent(context, testInDatamodel);
		}

		void Players::onEvent(const Player* source, CharacterAdded event)
		{
			const_cast<Player*>(source)->rebuildBackpack();
		}

		// Adds a new player, replacing one with the same user id, then assigns a team and fires PlayerAdded.
		void Players::onChildAdded(Instance* child)
		{
			Player* player = dynamic_cast<Player*>(child);
			if (!player)
				return;

			if (player->getUserID() > 0)
			{
				boost::shared_ptr<Instance> otherPlayer = getPlayerByID(player->getUserID());
				if (otherPlayer)
					otherPlayer->setParent(NULL);
			}

			boost::shared_ptr<std::vector<boost::shared_ptr<Instance> > >& myPlayers = players.write();
			myPlayers->push_back(shared_from(child));

			if (backendProcessing(this, true))
			{
				player->Notifier<Player, CharacterAdded>::addListener(this);
				player->rebuildBackpack();

				if (Teams* teams = ServiceProvider::find<Teams>(this))
					teams->assignNewPlayerToTeam(player);

				event_PlayerAdded.fire(this, shared_from(player));
			}
		}

		// Removes a leaving player and fires PlayerRemoving on the server.
		void Players::onChildRemoving(Instance* child)
		{
			Player* player = dynamic_cast<Player*>(child);
			if (!player)
				return;

			boost::shared_ptr<std::vector<boost::shared_ptr<Instance> > >& myPlayers = players.write();
			myPlayers->erase(std::find(myPlayers->begin(), myPlayers->end(), shared_from(child)));

			if (backendProcessing(this, false))
				event_PlayerRemoving.fire(this, shared_from(player));

			Notifier<Player, CharacterAdded>::disconnect(player, this);
		}

		bool Players::askAddChild(const Instance* instance) const
		{
			return dynamic_cast<const Player*>(instance) != NULL;
		}

		bool Players::canReportAbuse() const
		{
			return abuseReporter || clientIsPresent(this, true);
		}

		// Moves the plugin to a new network peer.
		void Players::setConnection(RakPeerInterface* peer)
		{
			if (this->peer)
				this->peer->DetachPlugin(plugin.get());

			this->peer = peer;

			if (peer)
				peer->AttachPlugin(plugin.get());
		}

		Player* Players::findLocalPlayer(const Instance* context)
		{
			Players* players = ServiceProvider::find<Players>(context);
			return players ? players->getLocalPlayer() : NULL;
		}

		ModelInstance* Players::findLocalCharacter(const Instance* context)
		{
			Player* player = Players::findLocalPlayer(context);
			return player ? player->getCharacter() : NULL;
		}

		// Creates or removes the abuse reporter for the given URL.
		void Players::setAbuseReportUrl(std::string value)
		{
			if (value.empty())
				abuseReporter.reset(NULL);
			else
				abuseReporter.reset(new AbuseReporter(value));
		}

		// Sets the player limit and notifies.
		void Players::setMaxPlayers(int value)
		{
			if (value != maxPlayers)
			{
				maxPlayers = value;
				raisePropertyChanged(propPlayerMaxCount);
			}
		}

		void Players::reportAbuse(boost::shared_ptr<Instance> player, std::string comment)
		{
			reportAbuse(dynamic_cast<Player*>(player.get()), comment);
		}

		// Finds the player who controls a character model.
		boost::shared_ptr<Instance> Players::playerFromCharacter(boost::shared_ptr<Instance> character)
		{
			boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > myPlayers = getPlayers();

			std::vector<boost::shared_ptr<Instance> >::const_iterator iter = myPlayers->begin();
			std::vector<boost::shared_ptr<Instance> >::const_iterator end = myPlayers->end();

			for (; iter != end; iter++)
			{
				if (static_cast<Player*>(iter->get())->getCharacter() == static_cast<ModelInstance*>(character.get()))
					return *iter;
			}

			return boost::shared_ptr<Instance>();
		}

		// Finds a player by user id.
		boost::shared_ptr<Instance> Players::getPlayerByID(int userID)
		{
			std::vector<boost::shared_ptr<Instance> >::const_iterator iter = players->begin();
			std::vector<boost::shared_ptr<Instance> >::const_iterator end = players->end();

			for (; iter != end; iter++)
			{
				if (static_cast<Player*>(iter->get())->getUserID() == userID)
					return *iter;
			}

			return boost::shared_ptr<Instance>();
		}

		// Raises an event when the local player's safe chat setting changes.
		void Players::onChildChanged(Instance* instance, const PropertyChanged& event)
		{
			if (instance == localPlayer.get() && &event.getProperty().getDescriptor() == &Player::prop_SuperSafeChat)
			{
				bool superSafe = localPlayer ? Player::prop_SuperSafeChat.getValue(localPlayer.get()) : false;
				Notifier<Players, SuperSafeChanged>::raise(SuperSafeChanged(superSafe));
			}
		}

		// Creates the local player, failing if one already exists.
		boost::shared_ptr<Instance> Players::createLocalPlayer(int userId)
		{
			if (localPlayer)
				throw std::runtime_error("Local player already exists");

			{
				Security::Impersonator impersonate(Security::Replicator);
				localPlayer = Creatable<Instance>::create<Player>();
			}
			localPlayer->setUserID(userId);
			localPlayer->setParent(this);
			raisePropertyChanged(propLocalPlayer);

			bool superSafe = localPlayer ? Player::prop_SuperSafeChat.getValue(localPlayer.get()) : false;
			Notifier<Players, SuperSafeChanged>::raise(SuperSafeChanged(superSafe));

			return localPlayer;
		}
	}

	void makeGuidString(std::string& result);

	namespace Network
	{
		// Returns the player who owns the given character.
		Player* Players::getPlayerFromCharacter(Instance* character)
		{
			Players* players = ServiceProvider::find<Players>(character);
			if (players)
			{
				boost::shared_ptr<Instance> found = players->playerFromCharacter(shared_from(character));
				return static_cast<Player*>(found.get());
			}
			else
			{
				return NULL;
			}
		}

		ChatMessage::ChatMessage(const char* message, boost::shared_ptr<Player> source)
		    : message(message), source(source)
		{
			makeGuidString(time);
		}

		// Adds a message to chat history and fires the chat events.
		void Players::addChatMessage(const ChatMessage& message)
		{
			chatHistory.push_front(message);

			while (chatHistory.size() > static_cast<size_t>(GameSettings::singleton().chatHistory))
				chatHistory.pop_back();

			Notifier<Players, ChatMessage>::raise(message);
			Player::event_Chatted.fire(message.source.get(), message.message, message.destination);
		}
	}
}

// Returns the local player's safe chat setting.
bool RBX::Network::Players::superSafeOn() const
{
	if (localPlayer)
		return Player::prop_SuperSafeChat.getValue(localPlayer.get());
	return false;
}

using namespace RBX::Reflection;

template class BoundFuncDesc<Instance, bool(boost::shared_ptr<Instance>), 1>;
template class BoundFuncDesc<Lighting, float(void), 0>;
template class BoundFuncDesc<PartInstance, float(void), 0>;

namespace RBX
{
	namespace Network
	{
		// Handles incoming chat packets.
		bool Players::OnReceive(RakPeerInterface* peer, Packet* packet)
		{
			switch (packet->data[0])
			{
				case ID_CHAT_ALL:
					try
					{
						RakNet::BitStream inBitstream(packet->data, packet->length, false);
						inBitstream.IgnoreBits(8);

						std::string scope;
						inBitstream >> scope;

						Guid::Data id;
						id.scope = &Name::lookup(scope);
						inBitstream >> id.index;

						Instance* player = NULL;
						GuidItem<Instance>::lookupByGuid(id, player);

						std::string message;
						inBitstream >> message;

						if (!player)
						{
							StandardOut::singleton()->print(MESSAGE_WARNING, "Chat message from unknown Player %s %s",
							    packet->systemAddress.ToString(true), message.c_str());
						}
						else if (player->getParent() == this)
						{
							ChatMessage event(message.c_str(), shared_from_polymorphic_downcast<Player>(player));
							addChatMessage(event);

							peer->Send(reinterpret_cast<const char*>(packet->data), packet->length, HIGH_PRIORITY,
							    RELIABLE, 2, packet->systemAddress, true);
						}
					}
					catch (std::exception& e)
					{
						StandardOut::singleton()->print(
						    MESSAGE_ERROR, "Players::OnReceive packet %d: %s", packet->data[0], e.what());
					}
					return false;

				case ID_REPORT_ABUSE:
					try
					{
						if (abuseReporter)
						{
							RakNet::BitStream inBitstream(packet->data, packet->length, false);
							inBitstream.IgnoreBits(8);

							AbuseReport report;
							inBitstream >> report.submitterID;
							inBitstream >> report.allegedAbuserID;
							inBitstream >> report.comment;

							abuseReporter->add(report, chatHistory);
						}
					}
					catch (std::exception& e)
					{
						StandardOut::singleton()->print(
						    MESSAGE_ERROR, "Players::OnReceive packet %d: %s", packet->data[0], e.what());
					}
					return false;

				default:
					return true;
			}
		}

		// Attaches chat history to a report and queues it for sending.
		void AbuseReporter::add(AbuseReport& r, const std::list<ChatMessage>& chatHistory)
		{
			std::for_each(
			    chatHistory.begin(), chatHistory.end(), boost::bind(&AbuseReport::addMessage, boost::ref(r), _1));

			{
				boost::mutex::scoped_lock lock(_data->requestSync);
				_data->queue.push(r);
			}

			requestProcessor->wake();
		}

		// Submits an abuse report about a player.
		void Players::reportAbuse(Player* player, std::string comment)
		{
			if (abuseReporter)
			{
				StandardOut::singleton()->print(MESSAGE_INFO, "Submitting abuse report from %s",
				    player ? player->getName().c_str() : "[[[anonymous]]]");

				AbuseReport report;
				report.submitterID = localPlayer ? localPlayer->getUserID() : 0;
				report.allegedAbuserID = player ? player->getUserID() : 0;
				report.comment = comment;
				abuseReporter->add(report, chatHistory);
			}
			else
			{
				StandardOut::singleton()->print(MESSAGE_INFO, "Sending abuse report to game server via Raknet");

				if (!peer)
					throw std::runtime_error("Can't report abuse: Not in a networked game");

				RakNet::BitStream bitStream;
				bitStream << static_cast<unsigned char>(ID_REPORT_ABUSE);
				bitStream << (localPlayer ? localPlayer->getUserID() : 0);
				bitStream << (player ? player->getUserID() : 0);
				bitStream << comment;

				peer->Send(&bitStream, HIGH_PRIORITY, RELIABLE, 2, UNASSIGNED_SYSTEM_ADDRESS, true);
			}
		}

		// Appends a player's simulation region to the region list.
		void Players::addClientRegion(boost::shared_ptr<Instance> child, Region2& region)
		{
			if (Player* player = dynamic_cast<Player*>(child.get()))
			{
				G3D::Vector4 r(player->clientSimulateLow.x, player->clientSimulateLow.y, player->clientSimulateHigh.x,
				    player->clientSimulateHigh.y);
				region.regions.append(r);
			}
		}

		void Players::buildClientRegion(Region2& region)
		{
			region.invert = true;
			visitChildren(boost::bind(&Players::addClientRegion, this, _1, region));
		}

		AbuseReporter::AbuseReporter(std::string abuseUrl) : _data(new data())
		{
			requestProcessor.reset(
			    new worker_thread(boost::bind(&AbuseReporter::processRequests, _data, abuseUrl), "rbx_abusereporter"));
		}

		// Adds a chat line with its sender id to the report.
		void AbuseReport::addMessage(const ChatMessage& cm)
		{
			int userID = cm.source ? cm.source->getUserID() : 0;
			Message m = {userID, cm.message, cm.time};
			messages.push_back(m);
		}
	}
}

// INFERRED: the dummy filter follows the disassembly; no original source.

bool WriteFileWithDirectories(const char* path, char* data, unsigned dataLength);
void AddSlash(char* input);

enum
{
	AOC_WRITE_TO_DISK = 4,
	AOC_SILENT_MODE = 8
};

LONG CrashReporter::ProcessException(_EXCEPTION_POINTERS* ExceptionInfo)
{
	_MINIDUMP_EXCEPTION_INFORMATION eInfo;
	char dumpFilepath[MAX_PATH];
	char appDescriptor[MAX_PATH];
	char dumpFilename[MAX_PATH];

	if (!(controls.actionToTake & AOC_SILENT_MODE))
	{
		sprintf(appDescriptor, "%s has crashed.\nGenerate a report?", controls.appName);
		if (MessageBox(NULL, appDescriptor, "Crash Reporter", MB_YESNO) == IDNO)
		{
			return EXCEPTION_CONTINUE_SEARCH;
		}
	}

	sprintf(appDescriptor, "%s %s", controls.appName, controls.appVersion);

	if (controls.actionToTake & AOC_WRITE_TO_DISK)
	{
		strcpy(dumpFilepath, controls.pathToMinidump);
		WriteFileWithDirectories(dumpFilepath, NULL, 0);
		AddSlash(dumpFilepath);

		strcpy(dumpFilename, appDescriptor);
		unsigned int length = strlen(appDescriptor);
		for (unsigned int i = 0; i < length; i++)
		{
			if (dumpFilename[i] == ':')
			{
				dumpFilename[i] = '.';
			}
		}

		strcat(dumpFilepath, dumpFilename);
		strcat(dumpFilepath, ".dmp");

		HANDLE hFile =
		    CreateFile(dumpFilepath, GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
		if (hFile == INVALID_HANDLE_VALUE)
		{
			return EXCEPTION_CONTINUE_SEARCH;
		}

		eInfo.ThreadId = GetCurrentThreadId();
		eInfo.ExceptionPointers = ExceptionInfo;
		eInfo.ClientPointers = FALSE;

		LONG result = EXCEPTION_EXECUTE_HANDLER;
		if (!MiniDumpWriteDump(GetCurrentProcess(), GetCurrentProcessId(), hFile, (MINIDUMP_TYPE)controls.minidumpType,
		        ExceptionInfo ? &eInfo : NULL, NULL, NULL))
		{
			result = EXCEPTION_CONTINUE_SEARCH;
		}

		CloseHandle(hFile);
		return result;
	}

	return EXCEPTION_EXECUTE_HANDLER;
}

LPTOP_LEVEL_EXCEPTION_FILTER WINAPI MyDummySetUnhandledExceptionFilter(LPTOP_LEVEL_EXCEPTION_FILTER)
{
	return NULL;
}

// Patches SetUnhandledExceptionFilter so later callers cannot replace the crash handler.
BOOL PreventSetUnhandledExceptionFilter()
{
	HMODULE kernel = LoadLibraryA("kernel32.dll");
	if (!kernel)
		return FALSE;
	void* entry = GetProcAddress(kernel, "SetUnhandledExceptionFilter");
	if (!entry)
		return FALSE;
	unsigned char jump[100];
	DWORD relative = (DWORD)&MyDummySetUnhandledExceptionFilter - ((DWORD)entry + 5);
	jump[0] = 0xE9;
	memcpy(&jump[1], &relative, sizeof(relative));
	SIZE_T written;
	return WriteProcessMemory(GetCurrentProcess(), entry, jump, sizeof(relative) + 1, &written);
}

LONG WINAPI CrashExceptionFilter(_EXCEPTION_POINTERS* ExceptionInfo)
{
	return CrashReporter::singleton->ProcessException(ExceptionInfo);
}

void CrashReporter::Start()
{
	SetUnhandledExceptionFilter(CrashExceptionFilter);
	PreventSetUnhandledExceptionFilter();
}

CrashReporter* CrashReporter::singleton = 0;

namespace RBX
{
	const char sNetworkSettings[] = "NetworkSettings";

	Reflection::EnumDesc<NetworkSettings::PhysicsSendMethod>::EnumDesc()
	    : EnumDescriptor("PhysicsSendMethod", typeid(NetworkSettings::PhysicsSendMethod))
	{
		addPair(NetworkSettings::ErrorComputation, "ErrorComputation");
		addPair(NetworkSettings::RoundRobin, "RoundRobin");
	}

	Reflection::EnumDesc<NetworkSettings::PhysicsReceiveMethod>::EnumDesc()
	    : EnumDescriptor("PhysicsReceiveMethod", typeid(NetworkSettings::PhysicsReceiveMethod))
	{
		addPair(NetworkSettings::Direct, "Direct");
		addPair(NetworkSettings::Interpolation, "Interpolation");
	}

	static Reflection::BoundProp<bool, 1> prop_PrintInstances(
	    "PrintInstances", "Diagnostics", &NetworkSettings::printInstances, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_PrintProperties(
	    "PrintProperties", "Diagnostics", &NetworkSettings::printProperties, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_PrintPacketBuffer("PrintPacketBuffer", "Diagnostics",
	    &NetworkSettings::printPacketBuffer, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_PrintPhysicsErrors("PrintPhysicsErrors", "Diagnostics",
	    &NetworkSettings::printPhysicsErrors, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_Test1(
	    "Test1", "Diagnostics", &NetworkSettings::test1, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_Test2(
	    "Test2", "Diagnostics", &NetworkSettings::test2, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_Test3(
	    "Test3", "Diagnostics", &NetworkSettings::test3, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_Test4(
	    "Test4", "Diagnostics", &NetworkSettings::test4, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<int, 1> prop_MaxSendBPS(
	    "MaxSendBPS", "Simulator", &NetworkSettings::maxSendBPS, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<int, 1> prop_MinExtraPing(
	    "MinExtraPing", "Simulator", &NetworkSettings::minExtraPing, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<int, 1> prop_ExtraPingVariance("ExtraPingVariance", "Simulator",
	    &NetworkSettings::extraPingVariance, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::EnumPropDescriptor<NetworkSettings, NetworkSettings::PhysicsSendMethod> prop_PhysicsSend(
	    "PhysicsSend", "Replication", &NetworkSettings::getPhysicsSendMethod, &NetworkSettings::setPhysicsSendMethod,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::EnumPropDescriptor<NetworkSettings, NetworkSettings::PhysicsReceiveMethod> prop_PhysicsReceive(
	    "PhysicsReceive", "Replication", &NetworkSettings::getPhysicsReceiveMethod,
	    &NetworkSettings::setPhysicsReceiveMethod, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<int, 1> prop_PhysicsReplicationUpdateRate("PhysicsReplicationUpdateRate",
	    "Replication", &NetworkSettings::physicsReplicationUpdateRate, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<int, 1> prop_MaxSendBuffer(
	    "MaxSendBuffer", "Replication", &NetworkSettings::maxSendBuffer, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<int, 1> prop_PhysicsMtuAdjust("PhysicsMtuAdjust", "Replication",
	    &NetworkSettings::physicsMtuAdjust, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<int, 1> prop_ReplicationMtuAdjust("ReplicationMtuAdjust", "Replication",
	    &NetworkSettings::replicationMtuAdjust, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<float, 1> prop_SendRate(
	    "SendRate", "Replication", &NetworkSettings::sendRate, Reflection::PropertyDescriptor::STANDARD);

	NetworkSettings::NetworkSettings()
	    : printPhysicsErrors(false),
	      printInstances(false),
	      printProperties(false),
	      printPacketBuffer(false),
	      physicsSendMethod(ErrorComputation),
	      physicsReceiveMethod(Interpolation),
	      physicsReplicationUpdateRate(3000),
	      test1(false),
	      test2(false),
	      test3(false),
	      test4(false),
	      physicsMtuAdjust(-80),
	      replicationMtuAdjust(-200),
	      maxSendBuffer(1),
	      sendRate(90.0f),
	      maxSendBPS(0),
	      minExtraPing(0),
	      extraPingVariance(0)
	{
		setName("Network");
	}

	// Sets how physics is sent.
	void NetworkSettings::setPhysicsSendMethod(const PhysicsSendMethod& value)
	{
		if (value != physicsSendMethod)
		{
			physicsSendMethod = value;
			raisePropertyChanged(prop_PhysicsSend);
		}
	}

	// Sets how physics is received.
	void NetworkSettings::setPhysicsReceiveMethod(const PhysicsReceiveMethod& value)
	{
		if (value != physicsReceiveMethod)
		{
			physicsReceiveMethod = value;
			raisePropertyChanged(prop_PhysicsReceive);
		}
	}

	namespace LDraw2Lua
	{
		std::string resolveMapPath(const char* name); // ContentProvider.cpp
	}

	// INFERRED: global 2D font SharedPtr defined in this unit (empty dynamic init).
	Ogre::SharedPtr<Ogre::RbxFont> font2d;

	int AdornRbxGfx::getWidth() const
	{
		return visualEngine->viewport->getActualWidth();
	}

	int AdornRbxGfx::getHeight() const
	{
		return visualEngine->viewport->getActualHeight();
	}

	// Draws 2D text with a bitmap font and returns its size.
	G3D::Vector2 AdornRbxGfx::drawFont2D(const std::string& s, const G3D::Vector2& pos2d, double size,
	    const G3D::Color4& color, const G3D::Color4& outline, XAlign xalign, YAlign yalign, Spacing spacing) const
	{
		G3D::Vector2 pos(pos2d.x, (getHeight() - 1) - pos2d.y);
		G3D::Vector2 bounds = font2d->draw2D(visualEngine, s, pos, size, color, outline, (Ogre::RbxFont::XAlign)xalign,
		    (Ogre::RbxFont::YAlign)yalign, (Ogre::RbxFont::Spacing)spacing);
		return G3D::Vector2(bounds.x, bounds.y);
	}

	// Destroys scene nodes, meshes and pooled sub-entities.
	AdornRbxGfx::~AdornRbxGfx()
	{
		meshes.clear();
		visualEngine->getSceneManager()->getRootSceneNode()->removeAndDestroyChild(rootNode->getName());
		visualEngine->getSceneManager()->getRootSceneNode()->removeChild(renderNode);
		delete renderNode;
		delete entity;
		for (int i = 0; i < static_cast<int>(freeSubEntities.size()); ++i)
			delete freeSubEntities[i];
		for (int i = 0; i < static_cast<int>(usedSubEntities.size()); ++i)
			delete usedSubEntities[i];
		for (int i = 0; i < static_cast<int>(explosionNodes.size()); ++i)
		{
			Ogre::ParticleSystem* effect = static_cast<Ogre::ParticleSystem*>(explosionNodes[i]->getAttachedObject(0));
			visualEngine->getSceneManager()->destroyParticleSystem(effect->getName());
			visualEngine->getSceneManager()->destroySceneNode(explosionNodes[i]->getName());
		}
		if (explosionRoot)
		{
			visualEngine->getSceneManager()->destroySceneNode(explosionRoot->getName());
		}
		for (int i = 0; i < static_cast<int>(sparkleNodes.size()); ++i)
		{
			Ogre::ParticleSystem* effect = static_cast<Ogre::ParticleSystem*>(sparkleNodes[i]->getAttachedObject(0));
			visualEngine->getSceneManager()->destroyParticleSystem(effect->getName());
			visualEngine->getSceneManager()->destroySceneNode(sparkleNodes[i]->getName());
		}
		if (sparkleRoot)
		{
			visualEngine->getSceneManager()->destroySceneNode(sparkleRoot->getName());
		}
		explosionNodes.clear();
		explosions.clear();
		sparkleNodes.clear();
		sparkles.clear();
	}

	// Returns a texture's pixel size.
	G3D::Rect2D AdornRbxGfx::getTextureSize(TextureProxyBaseRef _texture) const
	{
		_texture->resolve(reinterpret_cast<G3D::RenderDevice*>(visualEngine));
		Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().getByName(_texture->filename);
		size_t width = texture->getWidth();
		size_t height = texture->getHeight();
		return G3D::Rect2D(G3D::Vector2(width, height));
	}

	// Resets per-frame state, sets the particle budget from video memory and ages explosions.
	void AdornRbxGfx::prepareRenderPass()
	{
		unsigned int videoMemory = Ogre::getVideoMemory();
		int maxParticles = 10000;
		if (videoMemory < 60000000)
			maxParticles = 5000;
		else if (videoMemory > 300000000)
			maxParticles = 12000;

		particleCount = 0;
		std::map<std::string, Ogre::SceneNode*>::iterator it;
		for (it = explosions.begin(); it != explosions.end(); ++it)
		{
			Ogre::ParticleSystem* system = static_cast<Ogre::ParticleSystem*>(it->second->getAttachedObject(0));
			particleCount += system->getParticleQuota();
		}
		for (it = sparkles.begin(); it != sparkles.end(); ++it)
		{
			Ogre::ParticleSystem* system = static_cast<Ogre::ParticleSystem*>(it->second->getAttachedObject(0));
			particleCount += system->getParticleQuota();
		}

		int count = particleCount;
		if (count > maxParticles)
		{
			float scale = static_cast<float>(maxParticles) / count;
			for (it = explosions.begin(); it != explosions.end(); ++it)
			{
				Ogre::ParticleSystem* system = static_cast<Ogre::ParticleSystem*>(it->second->getAttachedObject(0));
				Ogre::ParticleEmitter* emitter = system->getEmitter(0);
				int quota = system->getParticleQuota();
				float minVelocity = emitter->getMinParticleVelocity();
				float maxVelocity = emitter->getMaxParticleVelocity();
				float duration = emitter->getDuration();
				system->setParticleQuota(static_cast<unsigned int>(quota * scale));
				float velocityScale = pow(scale, 1.0f / 3.0f);
				emitter->setMinParticleVelocity(velocityScale * minVelocity);
				emitter->setMaxParticleVelocity(velocityScale * maxVelocity);
				float newDuration = duration + (scale - 1.0f) * 0.4f;
				emitter->setMinDuration(newDuration);
				emitter->setMaxDuration(newDuration);
			}
			for (it = sparkles.begin(); it != sparkles.end(); ++it)
			{
				Ogre::ParticleSystem* system = static_cast<Ogre::ParticleSystem*>(it->second->getAttachedObject(0));
				system->getEmitter(0);
				system->setParticleQuota(1);
			}
			particleCount = maxParticles;
		}
	}

	// Queues each submesh with a transform and material.
	void AdornRbxGfx::addMesh(
	    const Ogre::MeshPtr& mesh, const Ogre::Matrix4& transform, const Ogre::MaterialPtr& material)
	{
		for (int i = 0; i < mesh->getNumSubMeshes(); ++i)
		{
			Ogre::RbxSubEntity* subEntity = allocateSubEntity();
			subEntity->setSubMesh(mesh->getSubMesh(i));
			subEntity->mTransform = transform;
			subEntity->setMaterial(material);
			entity->addSubEntity(subEntity);
		}
	}

	// Selects the texture for later 2D drawing.
	void AdornRbxGfx::setTexture(int id, TextureProxyBaseRef _texture)
	{
		if (_texture.isNull())
		{
			texture2d = "";
			return;
		}
		texture2d = _texture->filename;
		_texture->resolve(reinterpret_cast<G3D::RenderDevice*>(visualEngine));
	}

	// Selects a cached solid-colour material, creating it if it does not exist.
	// INFERRED: name and variant parameter meaning.
	void AdornRbxGfx::setColorMaterial(const G3D::Color4& color, int variant)
	{
		char name[64];
		_snprintf(name, sizeof(name), "adrnClr%.3f%.3f%.3f%.3f%d", color.r, color.g, color.b, color.a, variant);
		textureMaterial = Ogre::MaterialManager::getSingleton().getByName(name);
		if (textureMaterial.isNull())
		{
			textureMaterial = Ogre::MaterialManager::getSingleton().create(name, "General");
			Ogre::Pass* pass = textureMaterial->getTechnique(0)->getPass(0);
			pass->setAmbient(color.r, color.g, color.b);
			pass->setDiffuse(color.r, color.g, color.b, color.a);
			pass->setSpecular(color.r, color.g, color.b, color.a);
			pass->setShininess(10.0f);
			textureMaterial->setLightingEnabled(true);
		}
	}

	extern int nameCounter;

	void AdornRbxGfx::rect2d(const G3D::Rect2D& rect, const G3D::Color4& color) const
	{
		visualEngine->twoD->addQuad(texture2d, color, rect.x0(), (getHeight() - 1) - rect.y0(), rect.x1(),
		    (getHeight() - 1) - rect.y1(), 0, 0, 1, 1);
	}

	static inline void outlineRectangle2d(const AdornRbxGfx* adorn, Ogre::TwoDManager* twoD, float x0, float y0,
	    float x1, float y1, const G3D::Color4& color)
	{
		twoD->primitive(Ogre::RenderOperation::OT_LINE_LIST, x0, (adorn->getHeight() - 1) - y0, x1,
		    (adorn->getHeight() - 1) - y1, color);
	}

	void AdornRbxGfx::outlineRect2d(const G3D::Rect2D& rect, float thick, const G3D::Color4& color) const
	{
		outlineRectangle2d(this, visualEngine->twoD, rect.x0(), rect.y0(), rect.x1(), rect.y1(), color);
	}

	void AdornRbxGfx::line2d(const G3D::Vector2& p0, const G3D::Vector2& p1, const G3D::Color4& color) const
	{
		Ogre::TwoDManager* twoD = visualEngine->twoD;
		twoD->outlineRectangle(p0.x, (getHeight() - 1) - p0.y, p1.x, (getHeight() - 1) - p1.y, color);
	}

	// Returns the viewport rectangle.
	G3D::Rect2D AdornRbxGfx::getViewport() const
	{
		Ogre::Viewport* viewport = visualEngine->viewport;
		return G3D::Rect2D::xywh(viewport->getActualLeft(), viewport->getActualTop(), viewport->getActualWidth(),
		    viewport->getActualHeight());
	}

	// Clears this frame's temporary objects.
	void AdornRbxGfx::finishRenderPass()
	{
		rootNode->removeAndDestroyAllChildren();
		visualEngine->getSceneManager()->destroyAllManualObjects();
		nameCounter = 0;
		entity->clearSubEntities();
		releaseSubEntities();
	}

	namespace
	{
		// Gives each submesh the mesh bounding sphere on a scene node.
		void registerBounds(Ogre::MeshPtr& mesh, Ogre::RbxSceneNode* node)
		{
			Ogre::Sphere bounds(mesh->getBounds().getCenter(), mesh->getBoundingSphereRadius());
			for (int i = 0; i < static_cast<int>(mesh->getNumSubMeshes()); ++i)
				node->setSphere(mesh->getSubMesh(i), bounds);
		}
	}

	// Takes a sub-entity from the pool or creates one.
	Ogre::RbxSubEntity* AdornRbxGfx::allocateSubEntity()
	{
		Ogre::RbxSubEntity* subEntity;
		if (freeSubEntities.size() != 0)
		{
			subEntity = freeSubEntities[freeSubEntities.size() - 1];
			freeSubEntities.pop_back();
			usedSubEntities.push_back(subEntity);
			return subEntity;
		}
		subEntity = new Ogre::RbxSubEntity(entity);
		usedSubEntities.push_back(subEntity);
		return subEntity;
	}
}

namespace Ogre
{
	// INFERRED: converters returning by value (see RenderSceneNew.cpp).
	Vector3 toVector3(const G3D::Vector3& vector);
	ColourValue toColourValue(const G3D::Color4& color);
}

namespace RBX
{
	// Draws a box from a unit mesh cached by color.
	void AdornRbxGfx::box(const G3D::AABox& box, const G3D::Color4& solidColor, const G3D::Color4& wireColor)
	{
		IndexBox indexBox(G3D::Vector3(-1.0f, -1.0f, -1.0f), G3D::Vector3(1.0f, 1.0f, 1.0f));

		char key[64];
		_snprintf(key, sizeof(key), "c%d%d%d", static_cast<int>(solidColor.r * 255.0f), static_cast<int>(solidColor.g * 255.0f),
		    static_cast<int>(solidColor.b * 255.0f));
		Ogre::MeshPtr mesh = getMesh(std::string(key));
		if (mesh.isNull())
		{
			Ogre::SceneManager* manager = visualEngine->getSceneManager();
			Ogre::ManualObject* object = manager->createManualObject("box" + uniqueName());
			object->begin("", Ogre::RenderOperation::OT_TRIANGLE_LIST);
			object->colour(Ogre::toColourValue(solidColor));

			int index = 0;
			for (int face = 0; face < 6; ++face)
			{
				G3D::Vector3 v0;
				G3D::Vector3 v1;
				G3D::Vector3 v2;
				G3D::Vector3 v3;
				indexBox.getFaceCorners(face, v0, v1, v2, v3);
				object->normal(Ogre::toVector3(G3D::Vector3(IndexBox::INDEXBOX_FACE_TO_NORMAL[face][0],
				    IndexBox::INDEXBOX_FACE_TO_NORMAL[face][1], IndexBox::INDEXBOX_FACE_TO_NORMAL[face][2])));
				object->position(Ogre::toVector3(v0));
				object->index(index++);
				object->position(Ogre::toVector3(v1));
				object->index(index++);
				object->position(Ogre::toVector3(v2));
				object->index(index++);
				object->position(Ogre::toVector3(v0));
				object->index(index++);
				object->position(Ogre::toVector3(v2));
				object->index(index++);
				object->position(Ogre::toVector3(v3));
				object->index(index++);
			}

			object->end();
			object->setMaterialName(0, solidMaterial->getName());
			mesh = object->convertToMesh(
			    visualEngine->getSceneManager()->getName() + "bmsh" + Ogre::StringConverter::toString(meshes.size()),
			    Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
			registerMesh(std::string(key), mesh);
			Ogre::Sphere bounds(mesh->getBounds().getCenter(), mesh->getBoundingSphereRadius());
			renderNode->setSphere(mesh->getSubMesh(0), bounds);
		}

		Ogre::Matrix4 local;
		Ogre::Matrix4 transform;
		getObjectToWorld(
		    transform, Ogre::Vector3(0.0f, 0.0f, 0.0f), Ogre::Vector3(1.0f, 1.0f, 1.0f), Ogre::Quaternion(1, 0, 0, 0));
		local.makeTransform(Ogre::toVector3(box.center()),
		    Ogre::Vector3((box.high().x - box.low().x) * 0.5f, (box.high().y - box.low().y) * 0.5f,
		        (box.high().z - box.low().z) * 0.5f),
		    Ogre::Quaternion(1, 0, 0, 0));

		Ogre::Matrix4 combined = transform.concatenate(local);
		addMesh(mesh, combined, solidMaterial);
	}

	int nameCounter; // numbers uniqueName(); reset by finishRenderPass

	void AdornRbxGfx::setObjectToWorldMatrix(const G3D::CoordinateFrame& c)
	{
		objectToWorld = c;
	}

	void AdornRbxGfx::setColor(const G3D::Color4& color) {}

	void AdornRbxGfx::lineSegment(const G3D::LineSegment& lineSegment, const G3D::Color4& color, float scale) {}

	void AdornRbxGfx::axes(const G3D::Color4& xColor, const G3D::Color4& yColor, const G3D::Color4& zColor, float scale)
	{
	}

	// G3D and Ogre Matrix3 / Vector3 share their float layout, so the rotation and translation are passed straight through.
	void AdornRbxGfx::getObjectToWorld(Ogre::Matrix4& transform, const Ogre::Vector3& offset,
	    const Ogre::Vector3& scale, const Ogre::Quaternion& rotation)
	{
		Ogre::Quaternion q;
		q.FromRotationMatrix(reinterpret_cast<const Ogre::Matrix3&>(objectToWorld.rotation));
		q = q * rotation;
		transform.makeTransform(offset + reinterpret_cast<const Ogre::Vector3&>(objectToWorld.translation), scale, q);
	}

	// Builds an Ogre transform from the current object frame.
	void AdornRbxGfx::getObjectToWorld(Ogre::Matrix4& transform)
	{
		Ogre::Quaternion q;
		q.FromRotationMatrix(reinterpret_cast<const Ogre::Matrix3&>(objectToWorld.rotation));
		transform.makeTransform(
		    reinterpret_cast<const Ogre::Vector3&>(objectToWorld.translation), Ogre::Vector3(1, 1, 1), q);
	}

	std::string AdornRbxGfx::uniqueName()
	{
		int id = nameCounter++;
		return StringConverter<int>::convertToString(id);
	}

	// Returns used sub-entities to the pool.
	void AdornRbxGfx::releaseSubEntities()
	{
		for (int i = 0; i < static_cast<int>(usedSubEntities.size()); ++i)
			freeSubEntities.push_back(usedSubEntities[i]);
		usedSubEntities.clear();
	}

	TextureProxyBaseRef AdornRbxGfx::createTextureProxy(const std::string& filename)
	{
		return new RenderNew::TextureProxy(filename);
	}

	static Ogre::MeshPtr adornCylinderMesh;
	static std::string adornMeshSuffix("c01adorn");

	// Packs a radius and center into a shader vector.
	static inline void setSphereParam(Ogre::Vector4& p, float r, const Ogre::Vector3& c)
	{
		p.x = r;
		p.y = c.x;
		p.z = c.y;
		p.w = c.z;
	}

	static inline Ogre::SceneManager* cylSceneManager(Ogre::VisualEngine* e)
	{
		return e->getSceneManager();
	}

	// Draws a cylinder along the X axis if visible.
	void AdornRbxGfx::cylinderAlongX(
	    float radius, float length, const G3D::Color4& solidColor, const G3D::Color4& wireColor)
	{
		const Ogre::Vector3& position = reinterpret_cast<const Ogre::Vector3&>(objectToWorld.translation);
		Ogre::Sphere bounds(Ogre::Vector3(length * 0.5f + position.x, position.y, position.z),
		    (radius > length ? radius * 1.4f : length * 1.4f));
		if (!visualEngine->camera->isVisible(bounds, 0))
			return;
		setColorMaterial(solidColor, 0);
		Ogre::RbxAdornState state;
		if (adornCylinderMesh.isNull())
		{
			Ogre::ManualObject* object =
			    state.cylinder(cylSceneManager(visualEngine), "cyl" + uniqueName(), NULL, 1.0f, 1.0f, 1.0f, 12, 1);
			state.setOffset(Ogre::Vector3(0, 0, 1));
			state.disk(cylSceneManager(visualEngine), "dsk" + uniqueName(), object, 0.0f, 1.0f, 12, 1);
			state.setOffset(Ogre::Vector3(0, 0, 0));
			state.orientation = Ogre::RbxAdornState::Inside;
			state.disk(cylSceneManager(visualEngine), "dsk" + uniqueName(), object, 0.0f, 1.0f, 12, 1);
			object->setMaterialName(0, textureMaterial->getName());
			object->setMaterialName(1, textureMaterial->getName());
			object->setMaterialName(2, textureMaterial->getName());
			adornCylinderMesh = object->convertToMesh(cylSceneManager(visualEngine)->getName() + adornMeshSuffix,
			    Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
			Ogre::Mesh* mesh = adornCylinderMesh.getPointer();
			float meshRadius = adornCylinderMesh->getBoundingSphereRadius();
			Ogre::Vector4 parameter;
			setSphereParam(parameter, meshRadius, mesh->getBounds().getCenter());
			for (int i = 0; i < adornCylinderMesh->getNumSubMeshes(); ++i)
				renderNode->setSphere(adornCylinderMesh->getSubMesh(static_cast<unsigned short>(i)),
				    reinterpret_cast<const Ogre::Sphere&>(parameter));
		}
		Ogre::Matrix4 world;
		{
			Ogre::Quaternion orientation(1, 0, 0, 0);
			orientation.FromRotationMatrix(reinterpret_cast<const Ogre::Matrix3&>(objectToWorld.rotation));
			world.makeTransform(position, Ogre::Vector3(1, 1, 1), orientation);
		}
		Ogre::Matrix4 local;
		local.makeTransform(Ogre::Vector3(length * -0.5f, 0, 0), Ogre::Vector3(radius, radius, length),
		    Ogre::Quaternion(Ogre::Radian(Ogre::Degree(90)), Ogre::Vector3(0, 1, 0)));
		{
			Ogre::Matrix4 transform = world.concatenate(local);
			addMesh(adornCylinderMesh, transform, textureMaterial);
		}
	}

	std::string explosionMaterialScript = "material explosion/explosionMatl\n"
	                                      "{\n"
	                                      "\ttechnique\n"
	                                      "\t{\n"
	                                      "\t\tpass\n"
	                                      "\t\t{\n"
	                                      "\t\t\tlighting off\n"
	                                      "\t\t\tdepth_write off\n"
	                                      "\t\t\tscene_blend add\n"
	                                      "\n"
	                                      "\t\t\ttexture_unit\n"
	                                      "\t\t\t{\n"
	                                      "\t\t\t\ttexture explosion.png\n"
	                                      "\t\t\t\tcolour_op modulate\n"
	                                      "\t\t\t}\n"
	                                      "\t\t}\n"
	                                      "\t}\n"
	                                      "}\n";
	std::string explosionParticleScript = "explosion/explosion1\n"
	                                      "{\n"
	                                      "\tquota\t400\n"
	                                      "\tmaterial\texplosion/explosionMatl\n"
	                                      "\tparticle_width\t5\n"
	                                      "\tparticle_height\t5\n"
	                                      "\tcull_each\tfalse\n"
	                                      "\trenderer\tbillboard\n"
	                                      "\tsorted\tfalse\n"
	                                      "\tlocal_space\tfalse\n"
	                                      "\titeration_interval\t0\n"
	                                      "\tnonvisible_update_timeout\t0\n"
	                                      "\tbillboard_type\tpoint\n"
	                                      "\tbillboard_origin\tcenter\n"
	                                      "\tbillboard_rotation_type\tvertex\n"
	                                      "\tcommon_up_vector\t0 1 0\n"
	                                      "\tpoint_rendering\tfalse\n"
	                                      "\taccurate_facing\tfalse\n"
	                                      "\n"
	                                      "\temitter Point\n"
	                                      "\t{\n"
	                                      "\t\tangle\t180\n"
	                                      "\t\tcolour\t0.3 0.3 0.3 .6\n"
	                                      "\t\tcolour_range_start\t0.25 0.25 0.25 1\n"
	                                      "\t\tcolour_range_end\t0.5 0.5 0.5 1\n"
	                                      "\t\tdirection\t0 -1 0\n"
	                                      "\t\temission_rate\t20000\n"
	                                      "\t\tposition\t0 0 0\n"
	                                      "\t\tvelocity\t30\n"
	                                      "\t\tvelocity_min\t20\n"
	                                      "\t\tvelocity_max\t30\n"
	                                      "\t\ttime_to_live\t0.3\n"
	                                      "\t\ttime_to_live_min\t0.25\n"
	                                      "\t\ttime_to_live_max\t0.35\n"
	                                      "\t\tduration\t1.2\n"
	                                      "\t\tduration_min\t1.2\n"
	                                      "\t\tduration_max\t1.2\n"
	                                      "\t\trepeat_delay\t10000\n"
	                                      "\t\trepeat_delay_min\t10000\n"
	                                      "\t\trepeat_delay_max\t10000\n"
	                                      "\t}\n"
	                                      "\n"
	                                      "\taffector DeflectorPlane\n"
	                                      "\t{\n"
	                                      "\t\tplane_point\t0 0 0\n"
	                                      "\t\tplane_normal\t0 1 0\n"
	                                      "\t\tbounce\t0\n"
	                                      "\t}\n"
	                                      "\n"
	                                      "\taffector DirectionRandomiser\n"
	                                      "\t{\n"
	                                      "\t\trandomness\t0\n"
	                                      "\t\tscope\t1\n"
	                                      "\t\tkeep_velocity\tfalse\n"
	                                      "\t}\n"
	                                      "}\n";
	Ogre::MaterialPtr explosionMaterial;

	// Scales explosion particle count, speed and duration.
	// atoi("1.2") is 1, so the duration starts from 1 second, not the script's 1.2.
	static __forceinline void explosionParameters(
	    Ogre::ParticleSystem* system, Ogre::ParticleEmitter* emitter, float scale)
	{
		system->setParticleQuota(static_cast<unsigned>(static_cast<float>(atoi("400")) * scale));
		float minVelocity = static_cast<float>(pow(static_cast<double>(scale), static_cast<double>(0.333333343f)));
		emitter->setMinParticleVelocity(atoi("20") * minVelocity);
		float maxVelocity = static_cast<float>(pow(static_cast<double>(scale), static_cast<double>(0.333333343f)));
		emitter->setMaxParticleVelocity(atoi("30") * maxVelocity);
		emitter->setMinDuration(atoi("1.2") + (scale - 1.0f) * 0.4f);
		emitter->setMaxDuration(atoi("1.2") + (scale - 1.0f) * 0.4f);
	}

	// Creates or updates an explosion particle effect.
	void AdornRbxGfx::explosion(const G3D::Sphere& sphere, const G3D::Color4&, const G3D::Color4&)
	{
		Ogre::SceneNode* node;
		{
			const Ogre::Matrix3& rotation = reinterpret_cast<const Ogre::Matrix3&>(objectToWorld.rotation);
			Ogre::Quaternion orientation(1, 0, 0, 0);
			orientation.FromRotationMatrix(rotation);
			node = rootNode->createChildSceneNode(
			    reinterpret_cast<const Ogre::Vector3&>(objectToWorld.translation), orientation);
		}
		Ogre::Vector3 position;
		position = node->getPosition();
		char name[64];
		_snprintf(name, 64, "%.3f %.3f %.3f", position.x, position.y, position.z);
		Ogre::LogManager::getSingleton().logMessage(
		    Ogre::String("RBX expl ") + " r=" + Ogre::StringConverter::toString(sphere.radius));
		typedef std::map<Ogre::String, Ogre::SceneNode*> Cache;
		if (explosions.find(name) != explosions.end())
		{
			Ogre::ParticleSystem* system = static_cast<Ogre::ParticleSystem*>(explosions[name]->getAttachedObject(0));
			if (system->getNumParticles())
				return;
			Ogre::ParticleEmitter* emitter = system->getEmitter(0);
			explosionParameters(system, emitter, 1.0f);
			emitter->setEnabled(false);
			explosions.erase(explosions.find(name));
			return;
		}
		std::vector<Cache::iterator> retired;
		Cache::iterator it;
		for (it = explosions.begin(); it != explosions.end(); ++it)
			if (!static_cast<Ogre::ParticleSystem*>(it->second->getAttachedObject(0))->getNumParticles())
				retired.push_back(it);
		for (unsigned i = 0; i < retired.size(); ++i)
		{
			Ogre::ParticleSystem* system = static_cast<Ogre::ParticleSystem*>(retired[i]->second->getAttachedObject(0));
			Ogre::ParticleEmitter* emitter = system->getEmitter(0);
			emitter->setEnabled(false);
			explosions.erase(retired[i]);
			Ogre::LogManager::getSingleton().logMessage("RBX retired " + system->getName());
			explosionParameters(system, emitter, 1.0f);
		}
		float scale = sphere.radius * 0.25f;
		if (scale > 3.0f)
			scale = 3.0f;
		std::vector<Ogre::SceneNode*>& nodePool = explosionNodes;
		unsigned index;
		Ogre::SceneNode* selected;
		for (index = 0; index < nodePool.size(); ++index)
		{
			if (!static_cast<Ogre::ParticleSystem*>(nodePool[index]->getAttachedObject(0))->getEmitter(0)->getEnabled())
			{
				selected = nodePool[index];
				explosions[name] = selected;
				selected->setPosition(position.x, position.y, position.z);
				Ogre::ParticleSystem* system = static_cast<Ogre::ParticleSystem*>(selected->getAttachedObject(0));
				Ogre::ParticleEmitter* emitter = system->getEmitter(0);
				explosionParameters(system, emitter, scale);
				emitter->setEnabled(true);
				system->_update(0.001f);
				Ogre::LogManager::getSingleton().logMessage("RBX use " + system->getName());
				break;
			}
		}
		if (index == nodePool.size())
		{
			if (!Ogre::MaterialManager::getSingleton().resourceExists("explosion/explosionMatl"))
			{
				Ogre::DataStreamPtr script(new Ogre::MemoryDataStream(
				    const_cast<char*>(explosionMaterialScript.c_str()), explosionMaterialScript.size() + 1, false));
				Ogre::MaterialManager::getSingleton().parseScript(script, "General");
				explosionMaterial = Ogre::MaterialManager::getSingleton().getByName("explosion/explosionMatl");
				explosionMaterial->getTechnique(0)->getPass(0)->getTextureUnitState(0)->setTextureName(
				    LDraw2Lua::resolveMapPath("textures\\explosion.png"), Ogre::TEX_TYPE_2D);
				if (!Ogre::ParticleSystemManager::getSingleton().getTemplate("explosion/explosion1"))
				{
					Ogre::DataStreamPtr particles(new Ogre::MemoryDataStream(
					    const_cast<char*>(explosionParticleScript.c_str()), explosionParticleScript.size() + 1, false));
					Ogre::ParticleSystemManager::getSingleton().parseScript(particles, "General");
				}
			}
			if (!explosionRoot)
			{
				explosionRoot = visualEngine->getSceneManager()->getRootSceneNode()->createChildSceneNode(
				    visualEngine->getSceneManager()->getName() + "rbxexpl");
			}
			Ogre::ParticleSystem* system;
			{
				Ogre::String templateName("explosion/explosion1");
				Ogre::SceneManager* receiver = visualEngine->getSceneManager();
				system = receiver->createParticleSystem(
				    visualEngine->getSceneManager()->getName() + "expl" + Ogre::StringConverter::toString(index),
				    templateName);
			}
			if (!system)
			{
				Ogre::LogManager::getSingleton().logMessage("RBX Error creating psys");
				return;
			}
			Ogre::ParticleEmitter* emitter = system->getEmitter(0);
			explosionParameters(system, emitter, scale);
			selected = explosionRoot->createChildSceneNode();
			selected->attachObject(system);
			nodePool.push_back(selected);
			explosions[name] = selected;
			Ogre::LogManager::getSingleton().logMessage("RBX created " + system->getName());
		}
		selected->setPosition(position.x, position.y, position.z);
	}

	// Adds one vertex of the unit quad, which lies in the YZ plane and faces X.
	// INFERRED: a helper, because the compiler stops inlining in quad() as early as shipped only with these extra calls.
	static __forceinline void quadVertex(Ogre::ManualObject* object, float y, float z, int index)
	{
		object->position(0, y, z);
		object->normal(Ogre::Vector3(1, 0, 0));
		object->index(index);
	}

	static Ogre::MeshPtr adornQuadMesh;
	static std::string adornQuadSuffix("q0adorn");

	// Draws a quad facing X, skipping it when off screen or too far away.
	void AdornRbxGfx::quad(const G3D::Vector3& v0, const G3D::Vector3& v1, const G3D::Vector3& v2,
	    const G3D::Vector3& v3, const G3D::Color4& color)
	{
		float y = v0.y - v2.y;
		float z = v0.z - v2.z;
		if (y < 0)
			y = -y;
		if (z < 0)
			z = -z;
		float extent = y > z ? y : z;
		Ogre::Vector3 center(v0.x, (v1.y + v3.y + v2.y + v0.y) * 0.25f, (v1.z + v3.z + v0.z + v2.z) * 0.25f);
		const Ogre::Vector3& position = reinterpret_cast<const Ogre::Vector3&>(objectToWorld.translation);
		Ogre::Sphere bounds(position + center, extent * 1.4f);
		Ogre::Vector3 delta = position - visualEngine->getCamera()->getDerivedPosition();
		if (!visualEngine->getCamera()->isVisible(bounds, 0))
			return;
		if (delta.squaredLength() > extent * extent * 3600.0f)
			return;
		setColorMaterial(color, 0);
		if (!(v0.x == v1.x && v1.x == v2.x && v2.x == v3.x))
			throw std::runtime_error("Bad: quad not handled");
		if (adornQuadMesh.isNull())
		{
			Ogre::ManualObject* object = cylSceneManager(visualEngine)->createManualObject("ln" + uniqueName());
			object->begin("", Ogre::RenderOperation::OT_TRIANGLE_LIST);
			quadVertex(object, 0.5f, 0.5f, 0);
			quadVertex(object, -0.5f, 0.5f, 1);
			quadVertex(object, -0.5f, -0.5f, 2);
			quadVertex(object, 0.5f, 0.5f, 3);
			quadVertex(object, -0.5f, -0.5f, 4);
			quadVertex(object, 0.5f, -0.5f, 5);
			object->end();
			adornQuadMesh = object->convertToMesh(cylSceneManager(visualEngine)->getName() + adornQuadSuffix,
			    Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
			Ogre::Mesh* mesh = adornQuadMesh.getPointer();
			Ogre::Sphere meshBounds(mesh->getBounds().getCenter(), mesh->getBoundingSphereRadius());
			renderNode->setSphere(adornQuadMesh->getSubMesh(0), meshBounds);
		}
		Ogre::Matrix4 world;
		getObjectToWorld(world);
		Ogre::Matrix4 local;
		local.makeTransform(center, Ogre::Vector3(1, v2.y - v0.y, v2.z - v0.z), Ogre::Quaternion(1, 0, 0, 0));
		world = world * local;
		addMesh(adornQuadMesh, world, textureMaterial);
	}

	// Draws a thin cylinder along a ray.
	void AdornRbxGfx::ray(const G3D::Ray& value, const G3D::Color4& color, float)
	{
		setColorMaterial(color, 0);
		Ogre::RbxAdornState unusedQuadric;
		std::string key("ray0001");
		Ogre::MeshPtr mesh = getMesh(key);
		if (mesh.isNull())
		{
			Ogre::RbxAdornState quadric;
			Ogre::ManualObject* object =
			    quadric.cylinder(cylSceneManager(visualEngine), uniqueName(), 0, 0.05f, 0.05f, 1, 12, 1);
			quadric.setOffset(Ogre::Vector3(0, 0, 1));
			quadric.cylinder(cylSceneManager(visualEngine), uniqueName(), object, 0.15f, 0, 0.3f, 12, 1);
			quadric.orientation = Ogre::RbxAdornState::Inside;
			quadric.disk(cylSceneManager(visualEngine), uniqueName(), object, 0, 0.15f, 12, 1);
			quadric.setOffset(Ogre::Vector3(0, 0, 0));
			quadric.disk(cylSceneManager(visualEngine), uniqueName(), object, 0, 0.05f, 12, 1);
			for (int i = 0; i < 4; ++i)
				object->setMaterialName(i, textureMaterial->getName());
			mesh = object->convertToMesh(
			    cylSceneManager(visualEngine)->getName() + "amsh" + Ogre::StringConverter::toString(meshes.size()),
			    Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
			meshes[key] = mesh;
			Ogre::Mesh* rawMesh = mesh.getPointer();
			float radius = rawMesh->getBoundingSphereRadius();
			Ogre::Sphere parameter(rawMesh->getBounds().getCenter(), radius);
			for (int i = 0; i < mesh->getNumSubMeshes(); ++i)
			{
				renderNode->setSphere(mesh->getSubMesh(static_cast<unsigned short>(i)), parameter);
			}
		}
		float length = std::sqrt(value.direction.x * value.direction.x + value.direction.y * value.direction.y +
		                   value.direction.z * value.direction.z) *
		    (1.0f / 1.3f); // the arrow built above is 1.3 units long
		Ogre::Quaternion rotation = Ogre::Vector3(0, 0, 1).getRotationTo(
		    Ogre::Vector3(value.direction.x, value.direction.y, value.direction.z), Ogre::Vector3::ZERO);
		Ogre::Matrix4 world;
		getObjectToWorld(world, Ogre::Vector3(value.origin.x, value.origin.y, value.origin.z),
		    Ogre::Vector3(length * 0.5f, length * 0.5f, length), rotation);
		addMesh(mesh, world, textureMaterial);
	}

	static inline Ogre::ManualObject* emitUnitSphere(
	    Ogre::SceneManager* scene, const std::string& name, Ogre::RbxAdornState& quadric)
	{
		return quadric.sphere(scene, name, 0, 1, 17, 17);
	}

	// Draws a sphere using a shared unit sphere mesh.
	void AdornRbxGfx::sphere(const G3D::Sphere& value, const G3D::Color4& color, const G3D::Color4&)
	{
		Ogre::RbxAdornState quadric;
		int section = 0;
		setColorMaterial(G3D::Color4(color.r * 0.8f, color.g * 0.8f, color.b * 0.8f, color.a * 0.8f), 0);
		std::string key("sph0001");
		Ogre::MeshPtr mesh = getMesh(key);
		if (mesh.isNull())
		{
			Ogre::ManualObject* object = emitUnitSphere(visualEngine->getSceneManager(), "sph" + uniqueName(), quadric);
			for (; section < static_cast<int>(object->getNumSections()); ++section)
				object->setMaterialName(section, textureMaterial->getName());
			mesh = object->convertToMesh(
			    visualEngine->getSceneManager()->getName() + "smsh" + Ogre::StringConverter::toString(meshes.size()),
			    Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
			meshes[key] = mesh;
			Ogre::Mesh* sphereMesh = mesh.getPointer();
			float radius = sphereMesh->getBoundingSphereRadius();
			Ogre::Sphere parameter(sphereMesh->getBounds().getCenter(), radius);
			for (int i = 0; i < mesh->getNumSubMeshes(); ++i)
			{
				renderNode->setSphere(mesh->getSubMesh(static_cast<unsigned short>(i)), parameter);
			}
		}
		Ogre::Matrix4 world;
		getObjectToWorld(world, Ogre::Vector3(value.center.x, value.center.y, value.center.z),
		    Ogre::Vector3(value.radius, value.radius, value.radius), Ogre::Quaternion(1, 0, 0, 0));
		addMesh(mesh, world, textureMaterial);
	}

	// Returns the cached mesh with the given name, or a null pointer.
	// INFERRED: the method name; the signature is from the call sites.
	Ogre::MeshPtr AdornRbxGfx::getMesh(std::string name)
	{
		std::map<std::string, Ogre::MeshPtr>::iterator it;
		it = meshes.find(name);
		if (it != meshes.end())
			return it->second;
		return Ogre::MeshPtr();
	}

	G3D::Vector2 AdornRbxGfx::get2DStringBounds(const std::string& s, double size, Spacing spacing) const
	{
		G3D::Vector2 bounds = font2d->get2DStringBounds(s, size, (Ogre::RbxFont::Spacing)spacing);
		return G3D::Vector2(bounds.x, bounds.y);
	}

	// Caches a mesh by name with its bounds.
	void AdornRbxGfx::registerMesh(const std::string& name, const Ogre::MeshPtr& mesh)
	{
		meshes[name] = mesh;
		Ogre::Sphere bounds(mesh->getBounds().getCenter(), mesh->getBoundingSphereRadius());
		for (int i = 0; i < static_cast<int>(mesh->getNumSubMeshes()); ++i)
			renderNode->setSphere(mesh->getSubMesh(i), bounds);
	}

	// INFERRED: name; counter behind the "a3dr%d" / "loff%d" names (post-increment, then loff uses counter - 1).
	int adornNodeCounter;

	// Loads the fonts and creates the scene nodes used for adornments.
	AdornRbxGfx::AdornRbxGfx(Ogre::VisualEngine* context) : texture2d(""), explosionRoot(0), sparkleRoot(0)
	{
		visualEngine = context;
		if (font2d.isNull())
		{
			try
			{
				font2d = Ogre::RbxFont::fromFile(LDraw2Lua::resolveMapPath("Fonts\\comics.fnt"));
			}
			catch (std::exception&)
			{
			}
		}

		char name[8];
		_snprintf(name, 8, "a3dr%d", adornNodeCounter++);
		rootNode = visualEngine->getSceneManager()->createSceneNode(name);
		visualEngine->getSceneManager()->getRootSceneNode()->addChild(rootNode);

		renderNode = new Ogre::RbxSceneNode(context->getSceneManager(), std::string(name) + "opt");
		visualEngine->getSceneManager()->getRootSceneNode()->addChild(renderNode);

		entity = new Ogre::RbxEntity();
		entity->mVisibilityCulling = false;
		entity->mRecordHistory = false;
		Ogre::VisualEngine* engine = visualEngine;
		entity->setFrameHistory(&engine->frameHistory);
		renderNode->attachObject(entity);

		Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().getByName("rbxdummymesh");
		if (mesh.isNull())
			mesh = Ogre::MeshManager::getSingleton().createOrRetrieve("rbxdummymesh", "General").first;
		entity->setMesh(mesh);

		_snprintf(name, 8, "loff%d", adornNodeCounter - 1);
		solidMaterial = Ogre::MaterialManager::getSingleton().create(name, "General");
		solidMaterial->setLightingEnabled(false);
	}

	// Returns a handle radius that grows with distance so it stays clickable.
	float HitTest::distanceToHandleRadius(const G3D::Vector3& origin, const G3D::Vector3& point)
	{
		float distance = (origin - point).magnitude();
		float radius = 0.5f;
		if (distance > 0.5f / (3.14f / 180.0f))
			radius = distance * (3.14f / 180.0f);
		return radius;
	}

	// Tests a ray against a box part.
	bool HitTest::hitTestBox(
	    const Part& part, G3D::Ray& rayInPartCoords, G3D::Vector3& hitPointInPartCoords, float gridToReal)
	{
		G3D::Vector3 halfRealSize = part.gridSize * gridToReal * 0.5;
		return G3D::CollisionDetection::collisionLocationForMovingPointFixedAABox(rayInPartCoords.origin,
		    rayInPartCoords.direction, G3D::AABox(-halfRealSize, halfRealSize), hitPointInPartCoords);
	}

	// Tests a ray against a ball part.
	bool HitTest::hitTestBall(
	    const Part& part, G3D::Ray& rayInPartCoords, G3D::Vector3& hitPointInPartCoords, float gridToReal)
	{
		float radius = part.gridSize.x * gridToReal * 0.5;
		return G3D::CollisionDetection::collisionTimeForMovingPointFixedSphere(rayInPartCoords.origin,
		           rayInPartCoords.direction, G3D::Sphere(G3D::Vector3::ZERO3, radius),
		           hitPointInPartCoords) != G3D::inf();
	}

	// Tests a ray against a cylinder part.
	bool HitTest::hitTestCylinder(
	    const Part& part, G3D::Ray& rayInPartCoords, G3D::Vector3& hitPointInPartCoords, float gridToReal)
	{
		float radius = part.gridSize.z * gridToReal * 0.5;
		G3D::Vector3 p0(part.gridSize.x * gridToReal * 0.5, 0, 0);
		return G3D::CollisionDetection::collisionTimeForMovingPointFixedCapsule(rayInPartCoords.origin,
		           rayInPartCoords.direction, G3D::Capsule(G3D::Vector3::ZERO3, p0, radius),
		           hitPointInPartCoords) != G3D::inf();
	}

	// Runs the hit test matching the part's shape.
	bool HitTest::hitTest(
	    const Part& part, G3D::Ray& rayInPartCoords, G3D::Vector3& hitPointInPartCoords, float gridToReal)
	{
		switch (part.type)
		{
		case Part::BALL_PART:
			return hitTestBall(part, rayInPartCoords, hitPointInPartCoords, gridToReal);

		case Part::BLOCK_PART:
			return hitTestBox(part, rayInPartCoords, hitPointInPartCoords, gridToReal);

		case Part::CYLINDER_PART:
			return hitTestCylinder(part, rayInPartCoords, hitPointInPartCoords, gridToReal);
		}

		return false;
	}

	extern ContentProvider* guiContentProvider;

	// Returns a texture proxy for a content id, or null if loading fails.
	TextureProxyBaseRef Textures::getTextureProxy(Adorn* adorn, const ContentId& id)
	{
		try
		{
			std::string fileName = guiContentProvider->getFile(id);
			return adorn->createTextureProxy(fileName);
		}
		catch (std::exception&)
		{
			return NULL;
		}
	}

	G3D::GFontRef Fonts::fontRef;

	// Loads the Comics font on first use and returns it, ignoring load errors.
	G3D::GFontRef Fonts::getFont()
	{
		if (fontRef.isNull())
		{
			try
			{
				fontRef = G3D::GFont::fromFile(LDraw2Lua::resolveMapPath("Fonts\\comics.fnt"));
			}
			catch (std::exception&)
			{
			}
		}

		return fontRef;
	}
}

namespace RBX
{
	class Joint;
	class Primitive;

	// Forward declaration for JointBuilder::canJoin.
	class JointBuilder
	{
	public:
		static Joint* canJoin(Primitive* p0, Primitive* p1);
	};

	static bool inIgnoreGroup(std::set<Primitive*>* ignoreGroup, Primitive* p)
	{
		return ignoreGroup != NULL && ignoreGroup->find(p) != ignoreGroup->end();
	}

	// Creates any possible joints between the part and touching parts outside the ignored group.
	void World::createJoints(Primitive* p, std::set<Primitive*>* ignoreGroup)
	{
		numLinkCalls++;
		tempPrimitives.fastClear();
		contactManager->getPrimitivesTouchingExtents(p->getFastFuzzyExtents(), p, tempPrimitives);

		for (int i = 0; i < tempPrimitives.length(); i++)
		{
			Primitive* currentPrim = tempPrimitives[i];

			if (!inIgnoreGroup(ignoreGroup, currentPrim))
			{
				if (!Primitive::getJoint(p, currentPrim))
				{
					Joint* canJoin = JointBuilder::canJoin(p, currentPrim);
					if (canJoin)
					{
						insertJoint(canJoin);
						inJointNotification = true;
						Notifier<World, AutoJoin>::raise(AutoJoin(canJoin));
						inJointNotification = false;
					}
				}
			}
		}
	}

	// Destroys every non-free, non-anchor joint of the part except those into the ignored group.
	void World::destroyJoints(Primitive* p, std::set<Primitive*>* ignoreGroup)
	{
		for (int i = p->getNumJoints() - 1; i >= 0; i--)
		{
			Joint* j = p->getJoint(i);
			Joint::JointType jointType = j->getJointType();
			if (jointType != Joint::FREE_JOINT && jointType != Joint::ANCHOR_JOINT)
			{
				Primitive* otherPrim = j->otherPrimitive(p);
				if (!inIgnoreGroup(ignoreGroup, otherPrim))
				{
					inJointNotification = true;
					Notifier<World, AutoDestroy>::raise(AutoDestroy(j));
					inJointNotification = false;
				}
			}
		}
	}

	void World::onAssemblyExtentsChanged(Assembly* a)
	{
		PrimIterator end = a->assemblyPrimEnd();

		for (PrimIterator it = a->assemblyPrimBegin(); it != end; ++it)
		{
			contactManager->onPrimitiveExtentsChanged(*it);
		}
	}

	void World::doBreakJoints()
	{
		std::set<Joint*>::iterator it = breakableJoints.begin();

		while (it != breakableJoints.end())
		{
			Joint* joint = *it;
			++it;

			if (joint->inKernel() && joint->isBroken())
			{
				inJointNotification = true;
				Notifier<World, AutoDestroy>::raise(AutoDestroy(joint));
				inJointNotification = false;
			}
		}
	}

	// INFERRED: file-local helper (no code of its own): the 2008 moving test of an assembly (SleepInfo +0x18 behind a NULL test, states AWAKE / RECURSIVE_WAKE_PENDING / WAKE_PENDING in that order, as the SleepStage isMoving inline).
	static inline bool assemblyIsMoving(Assembly* a)
	{
		int state = AssemblyLayout::getSleepStatus(a);
		return state == Sim::AWAKE || state == Sim::RECURSIVE_WAKE_PENDING || state == Sim::WAKE_PENDING;
	}

	void World::preStep(int unused)
	{
		for (int i = 0; i < primitives.size(); i++)
		{
			Primitive* p = primitives[i];
			Assembly* a = p->getAssembly();
			bool moving = assemblyIsMoving(a);

			if (moving && p != a->getRootClump()->getRootPrimitive())
				continue;

			p->getCoordinateFrame();

			if (!moving)
				p->getFastFuzzyExtents();
		}
	}

	void World::preStepInner()
	{
		movingPrimitives.resize(0);

		for (int i = 0; i < primitives.size(); i++)
		{
			Primitive* p = primitives[i];
			Assembly* a = p->getAssembly();
			if (assemblyIsMoving(a))
			{
				movingPrimitives.append(p);

				if (p != a->getRootClump()->getRootPrimitive())
					p->getCoordinateFrame();

				p->getFastFuzzyExtents();
			}
		}
	}

	void World::computeFallen(G3D::Array<Primitive*>& fallen) const
	{
		const SleepStage::AssemblySet& awake =
		    static_cast<SleepStage*>(jointStage->findStage(IStage::SLEEP_STAGE))->getAwakeAssemblies();

		for (SleepStage::AssemblySet::const_iterator cIt = awake.begin(); cIt != awake.end(); cIt++)
		{
			Assembly* assembly = *cIt;

			if (assembly->getRootClump()->getRootPrimitive()->getCoordinateFrame().translation.y < -500.0f)
			{
				PrimIterator pEnd = assembly->assemblyPrimEnd();

				for (PrimIterator it = assembly->assemblyPrimBegin(); it != pEnd; ++it)
				{
					Primitive* p = *it;

					if (p->getCoordinateFrame().translation.y < -500.0f)
						fallen.append(p);
				}
			}
		}
	}

	void World::insertPrimitive(Primitive* p)
	{
		primitives.fastAppend(p);
		p->world = this;

		static_cast<CleanStage*>(jointStage)->onPrimitiveAdded(p);
		contactManager->onPrimitiveAdded(p);
	}

	void World::removePrimitive(Primitive* p)
	{
		destroyJoints(p, NULL);

		contactManager->onPrimitiveRemoved(p);

		static_cast<CleanStage*>(jointStage)->onPrimitiveRemoving(p);

		primitives.fastRemove(p);

		p->world = NULL;
	}

	void World::insertJoint(Joint* j)
	{
		Primitive* p0 = j->getPrimitive(0);
		Primitive* p1 = j->getPrimitive(1);

		if (p0 && p1 && p0 != p1)
		{
			if (Joint* existing = Primitive::getJoint(p0, p1))
				destroyJoint(existing);
		}

		static_cast<IWorldStage*>(jointStage)->onEdgeAdded(j);
		numJoints++;
		if (j->isBreakable())
			breakableJoints.insert(j);
	}

	// INFERRED name; see World.h.
	void World::notifyAssemblyPhysics(Assembly* a, bool on)
	{
		Primitive* root = a->getRootClump()->getRootPrimitive();

		if (on)
		{
			AssemblyPhysicsOn e;
			e.primitive = root;
			Notifier<World, AssemblyPhysicsOn>::raise(e);
		}
		else
		{
			AssemblyPhysicsOff e;
			e.primitive = root;
			Notifier<World, AssemblyPhysicsOff>::raise(e);
		}
	}

	void World::removeFromBreakable(Joint* j)
	{
		if (j->isBreakable())
			breakableJoints.erase(j);
	}

	// Removes a joint from the breakable list and joint stage.
	void World::removeJoint(Joint* j)
	{
		removeFromBreakable(j);

		// INFERRED: World.h types jointStage as IStage* (2008: a CleanStage); the call is IWorldStage slot 5.
		static_cast<IWorldStage*>(jointStage)->onEdgeRemoving(j);

		numJoints--;
	}

	void World::ticklePrimitive(Primitive* p, bool value)
	{
		Assembly* assembly = p->getAssembly();
		if (assembly)
			static_cast<SleepStage*>(jointStage->findStage(IStage::SLEEP_STAGE))->onWakeUpRequest(assembly, value);
	}

	World::EThrottle World::environmentalThrottle = World::DefaultAuto; // 0097ac54 (.bss, 0)
	int SpatialHash::gridSize = 8;                                      // 009625ac (.data, initial 8)
	bool ContactManager::ignoreBool = false;                            // INFERRED: address unknown, zero

	Kernel& World::getKernel()
	{
		return *jointStage->getKernel();
	}

	const Kernel& World::getKernel() const
	{
		return *jointStage->getKernel();
	}

	int World::getMetric(IWorldStage::MetricType metricType) const
	{
		return jointStage->getMetric(metricType);
	}

	// Tells every contact on the primitive that its parameters changed.
	void World::onPrimitiveContactParametersChanged(Primitive* p)
	{
		for (Contact* curContact = p->getFirstContact(); curContact != NULL; curContact = p->getNextContact(curContact))
		{
			curContact->onPrimitiveContactParametersChanged();
		}
	}

	void World::onPrimitiveExtentsChanged(Primitive* p)
	{
		contactManager->onPrimitiveExtentsChanged(p);
	}

	void World::onPrimitiveGeometryTypeChanged(Primitive* p)
	{
		contactManager->onPrimitiveGeometryTypeChanged(p);
	}

	void World::onPrimitiveTouched(Primitive* touchP, Primitive* touchOtherP)
	{
		touch.append(touchP);
		touchOther.append(touchOtherP);
	}

	// Number of spatial hash nodes in use.
	int World::getNumHashNodes() const
	{
		return contactManager->getSpatialHash().getNodesOut();
	}

	// Longest spatial hash bucket seen.
	int World::getMaxBucketSize() const
	{
		return contactManager->getSpatialHash().getMaxBucket();
	}

	void World::createJoints(Primitive* p)
	{
		createJoints(p, NULL);
	}

	void World::destroyJoints(Primitive* p)
	{
		destroyJoints(p, NULL);
	}

	// Creates joints between these primitives and the rest of the world.
	void World::createJointsToWorld(const G3D::Array<Primitive*>& primitives)
	{
		std::set<Primitive*> ignore;
		for (int i = 0; i < primitives.size(); i++)
			ignore.insert(primitives[i]);

		for (int i = 0; i < primitives.size(); i++)
			createJoints(primitives[i], &ignore);
	}

	// Destroys joints between these primitives and the rest of the world.
	void World::destroyJointsToWorld(const G3D::Array<Primitive*>& primitives)
	{
		std::set<Primitive*> ignore;
		for (int i = 0; i < primitives.size(); i++)
			ignore.insert(primitives[i]);

		for (int i = 0; i < primitives.size(); i++)
			destroyJoints(primitives[i], &ignore);
	}

	// Forwards joint endpoint changes to the first stage.
	void World::onJointPrimitiveNulling(Joint* j, Primitive* p)
	{
		jointStage->onJointPrimitiveNulling(j, p);
	}

	void World::onJointPrimitiveSet(Joint* j, Primitive* p)
	{
		jointStage->onJointPrimitiveSet(j, p);
	}

	void World::insertContact(Contact* c)
	{
		jointStage->onEdgeAdded(c);
		numContacts++;
	}

	void World::destroyContact(Contact* c)
	{
		jointStage->onEdgeRemoving(c);
		delete c;
		numContacts--;
	}

	// Finds the sim job stage.
	SimJobStage& World::getSimJobStage()
	{
		return *rbx_static_cast<SimJobStage*>(jointStage->findStage(IStage::SIMJOB_STAGE));
	}

	// Finds the sleep stage.
	SleepStage* World::getSleepStage()
	{
		return rbx_static_cast<SleepStage*>(jointStage->findStage(IStage::SLEEP_STAGE));
	}

	const SleepStage* World::getSleepStage() const
	{
		return rbx_static_cast<SleepStage*>(jointStage->findStage(IStage::SLEEP_STAGE));
	}

	void World::onPrimitiveCanCollideChanged(Primitive* p)
	{
		rbx_static_cast<ClumpStage*>(jointStage->findStage(IStage::CLUMP_STAGE))->onPrimitiveCanSleepChanged(p);
	}

	void World::onPrimitiveAddedAnchor(Primitive* p)
	{
		rbx_static_cast<ClumpStage*>(jointStage->findStage(IStage::CLUMP_STAGE))->onPrimitiveAddedAnchor(p);
	}

	void World::onPrimitiveRemovingAnchor(Primitive* p)
	{
		rbx_static_cast<ClumpStage*>(jointStage->findStage(IStage::CLUMP_STAGE))->onPrimitiveRemovedAnchor(p);
	}

	void World::update()
	{
		rbx_static_cast<ClumpStage*>(jointStage->findStage(IStage::CLUMP_STAGE))->process();
	}

	void World::destroyJoint(Joint* j)
	{
		inJointNotification = true;
		Notifier<World, AutoDestroy>::raise(AutoDestroy(j));
		inJointNotification = false;
	}

	// Advances the physics simulation by the number of fixed steps covering the interval.
	float World::step(float desiredInterval, unsigned int unused, bool moveBodiesTest)
	{
		inStepCode = true;
		Profiling::Mark mark(*profilingWorldStep, true);
		double startTick = G3D::System::getTick();
		int steps = G3D::max(1, G3D::iRound(floorf(desiredInterval * Constants::worldStepsPerSec())));
		int uiStep = worldStepId / Constants::worldStepsPerUiStep();
		{
			Profiling::Mark markAssembly(*profilingAssemblyStep, false);
			rbx_static_cast<ClumpStage*>(jointStage->findStage(IStage::CLUMP_STAGE))->process();
		}
		{
			Profiling::Mark markUi(*profilingUiStep, false);
			inStepCode = false;
			doBreakJoints();
			inStepCode = true;
			touch.fastClear();
			touchOther.fastClear();
			rbx_static_cast<ClumpStage*>(jointStage->findStage(IStage::CLUMP_STAGE))->stepUi(uiStep);
			getSimJobStage().notifyMovingPrimitives();
		}
		{
			Profiling::Mark markPreStep(*profilingPreStep, false);
			preStep(unused);
		}
		bool throttling = false;
		int unthrottled = 0;
		for (int i = 0; i < steps; ++i)
		{
			{
				Profiling::Mark markInner(*profilingPreStepInner, false);
				preStepInner();
			}
			{
				Profiling::Mark markBroadphase(*profilingBroadphase, false);
				if (!moveBodiesTest)
					contactManager->stepWorld(movingPrimitives);
			}
			jointStage->stepWorld(worldStepId, uiStep, throttling, moveBodiesTest);
			unthrottled += !throttling;
			switch (environmentalThrottle)
			{
			case DefaultAuto: {
				double elapsed = G3D::System::getTick() - startTick;
				throttling = elapsed > (i + 1) * Constants::worldDt();
				break;
			}
			case Random:
				throttling = i % 2 == 0;
				break;
			case Always:
				throttling = true;
				break;
			default:
				throttling = false;
			}
			++worldStepId;
		}
		inStepCode = false;
		throttlePercentage = (float)unthrottled / (float)steps;
		return Constants::worldDt() * steps;
	}

	// Creates joints for every primitive in the world.
	void World::joinAll()
	{
		for (int i = 0; i < primitives.size(); i++)
			// Same as createJoints(Primitive*).
			createJoints(primitives[i], NULL);
	}

	// Builds the stage pipeline and contact manager and parents the profilers.
	World::World()
	    : throttlePercentage(100.0f),
	      contactManager(new ContactManager(this)),
	      jointStage(new CleanStage(
	          NULL, this)), // first 2008 stage is a CleanStage 0064a310 (new 0x10); it news the JointStage
	      inStepCode(false),
	      inJointNotification(false),
	      worldStepId(0),
	      numJoints(0),
	      numContacts(0),
	      numLinkCalls(0),
	      profilingWorldStep(new Profiling::CodeProfiler("World Step")),
	      profilingPreStep(new Profiling::CodeProfiler("Pre Step")),
	      profilingAssemblyStep(new Profiling::CodeProfiler("Assembly Step")),
	      profilingUiStep(new Profiling::CodeProfiler("UI Step")),
	      profilingPreStepInner(new Profiling::CodeProfiler("Pre Step 8 Inner")),
	      profilingBroadphase(new Profiling::CodeProfiler("Broadphase"))
	{
		profilingAssemblyStep->parent = profilingWorldStep.get();
		profilingUiStep->parent = profilingWorldStep.get();
		profilingPreStep->parent = profilingWorldStep.get();
		profilingPreStepInner->parent = profilingWorldStep.get();
		profilingBroadphase->parent = profilingWorldStep.get();
		getSleepStage()->profilingCollision->parent = profilingWorldStep.get();
		getSleepStage()->profilingWake->parent = profilingWorldStep.get();
		getSleepStage()->profilingSleep->parent = profilingWorldStep.get();
		getKernel().profilingKernel->parent = profilingWorldStep.get();
	}

	// Asserts the world is empty, then frees the pipeline and contact manager.
	World::~World()
	{
		RBXASSERT(numJoints == 0);
		RBXASSERT(numContacts == 0);
		RBXASSERT(primitives.size() == 0);
		RBXASSERT(breakableJoints.size() == 0);

		delete jointStage;
		delete contactManager;
	}

	void IWorldStage::onEdgeAdded(Edge* e)
	{
		e->putInPipeline(this);
		getDownstreamWS()->onEdgeAdded(e);
	}

	void IWorldStage::onEdgeRemoving(Edge* e)
	{
		getDownstreamWS()->onEdgeRemoving(e);
		e->removeFromStage(this);
	}

	int IWorldStage::getMetric(MetricType metricType)
	{
		return getDownstreamWS()->getMetric(metricType);
	}

	JointStage::JointStage(IStage* upstream, World* world) : IWorldStage(upstream, new ClumpStage(this, world), world)
	{
	}

	IStage::StageType JointStage::getStageType()
	{
		return JOINT_STAGE;
	}

	JointStage::~JointStage() {}

	// Reports whether both ends of an edge have passed this stage.
	bool JointStage::edgeHasPrimitivesDownstream(Edge* e)
	{
		Primitive* p0 = e->getPrimitive(0);
		Primitive* p1 = e->getPrimitive(1);
		if (p0->inPipeline() && p1->inPipeline() && p0->downstreamOfStage(this) && p1->downstreamOfStage(this))
			return true;
		return false;
	}

	// Records a joint as incomplete and indexes it by each primitive it connects.
	// INFERRED: 00668850 calls insertToListAndMap 00668340 out of line
	__declspec(noinline) void JointStage::insertToListAndMap(Edge* e)
	{
		Joint* j = rbx_static_cast<Joint*>(e);
		incompleteJoints.insert(j);
		if (Primitive* p0 = j->getPrimitive(0))
			jointMap.insert(std::make_pair(p0, j));
		if (Primitive* p1 = j->getPrimitive(1))
			jointMap.insert(std::make_pair(p1, j));
	}

	// Removes one part-to-joint entry from the lookup map.
	void JointStage::removeFromMap(Joint* j, Primitive* p)
	{
		do
		{
			if (p == NULL)
				break;
			JointMap::iterator pos;
			for (pos = jointMap.lower_bound(p); pos != jointMap.upper_bound(p); ++pos)
			{
				if (pos->second == j)
				{
					jointMap.erase(pos);
					return;
				}
			}
		} while (0);
	}

	// The part's current stage, read from memory again.
	// INFERRED: the cast and the barrier stand for edgeHasPrimitivesDownstream inlined into onPrimitiveAdded 006685b0, which reads
	// this stage's type before the first part's; the plain call compiles to the other order.
	static IStage* rereadStage(IPipelined* p)
	{
		_ReadWriteBarrier();
		return *reinterpret_cast<IStage**>(reinterpret_cast<char*>(p) + 4);
	}

	static bool isDownstream(IStage* current, JointStage* stage)
	{
		return (int)current->getStageType() > (int)stage->getStageType();
	}

	// Returns true if both ends of an edge are ready further down the pipeline.
	static bool bothEndsDownstream(JointStage* stage, Edge* e)
	{
		Primitive* prim0 = e->getPrimitive(0);
		Primitive* prim1 = e->getPrimitive(1);
		return prim0->inPipeline() && prim1->inPipeline() && isDownstream(rereadStage(prim0), stage) &&
		       prim1->downstreamOfStage(stage);
	}

	// Adds a primitive and passes on any joints whose other end is ready.
	void JointStage::onPrimitiveAdded(Primitive* p)
	{
		p->putInPipeline(this);

		static_cast<ClumpStage*>(getDownstream())->onPrimitiveAdded(p);

		std::vector<Joint*> jointsToPush;

		JointMap::iterator pos;

		for (pos = jointMap.Base::lower_bound(p); pos != jointMap.upper_bound(p); ++pos)
		{
			if (bothEndsDownstream(this, pos->second))
			{
				jointsToPush.push_back(pos->second);
			}
		}

		for (unsigned int i = 0; i < jointsToPush.size(); ++i)
		{
			Joint* j = jointsToPush[i];

			incompleteJoints.erase(j);
			removeFromMap(j, j->getPrimitive(0));
			removeFromMap(j, j->getPrimitive(1));

			getDownstreamWS()->onEdgeAdded(j);
		}
	}

	// Passes a ready edge downstream, otherwise stores it as incomplete.
	void JointStage::onEdgeAdded(Edge* e)
	{
		e->putInStage(this);
		if (edgeHasPrimitivesDownstream(e))
			getDownstreamWS()->onEdgeAdded(e);
		else
			insertToListAndMap(e);
	}

	// Removes an edge from downstream or from the waiting lists.
	void JointStage::onEdgeRemoving(Edge* e)
	{
		if (e->downstreamOfStage(this))
		{
			getDownstreamWS()->onEdgeRemoving(e);
		}
		else
		{
			Joint* j = rbx_static_cast<Joint*>(e);
			incompleteJoints.erase(j);
			removeFromMap(j, j->getPrimitive(0));
			removeFromMap(j, j->getPrimitive(1));
		}
		e->removeFromStage(this);
	}

	// Pulls a part's joints back into this stage before the part leaves.
	void JointStage::onPrimitiveRemoving(Primitive* p)
	{
		std::vector<Joint*> moveJoints;

		for (Joint* j = p->getFirstJoint(); j; j = p->getNextJoint(j))
		{
			if (j->getJointType() != Joint::ANCHOR_JOINT && j->getJointType() != Joint::FREE_JOINT &&
			    j->downstreamOfStage(this))
				moveJoints.push_back(j);
		}

		for (size_t i = 0; i < moveJoints.size(); ++i)
		{
			Joint* j = moveJoints[i];
			getDownstreamWS()->onEdgeRemoving(j);
			insertToListAndMap(j);
		}

		rbx_static_cast<ClumpStage*>(getDownstream())->onPrimitiveRemoving(p);
		p->removeFromStage(this);
	}

	void RunningAverageState::update(const G3D::CoordinateFrame& cofm, float radius)
	{
		float weightNew = 1.0f - 0.75f;
		position = 0.75f * position + weightNew * cofm.translation;
		angles = (angles * 0.75f) + (Quaternion(cofm.rotation) * (weightNew * radius));
	}

	// Reports whether a body has stayed within tolerance of its average pose.
	bool RunningAverageState::withinTolerance(const G3D::CoordinateFrame& cofm, float radius, float tolerance)
	{
		G3D::Vector3 deltaPos = Math::vector3Abs(position - cofm.translation);
		if (Math::maxAxisLength(deltaPos) > tolerance)
			return false;
		Quaternion deltaAngles = Quaternion(cofm.rotation) * radius;
		if ((angles - deltaAngles).maxComponent() > tolerance)
			return false;
		return true;
	}

	// Compares the parts' facing surfaces and returns a suitable new joint, or null.
	Joint* JointBuilder::canJoin(Primitive* p0, Primitive* p1)
	{
		const Extents& extents0 = p0->getFastFuzzyExtents();
		const Extents& extents1 = p1->getFastFuzzyExtents();

		if (extents0.separatedByMoreThan(extents1, 0.05f))
		{
			return NULL;
		}

		const G3D::CoordinateFrame& c0 = p0->getCoordinateFrame();
		const G3D::CoordinateFrame& c1 = p1->getCoordinateFrame();

		for (int i = 0; i < 6; i++)
		{
			int axis = i % 3;
			G3D::Vector3 faceNormal;
			faceNormal.x = c0.rotation[0][axis];
			faceNormal.y = c0.rotation[1][axis];
			faceNormal.z = c0.rotation[2][axis];
			faceNormal *= ((i / 3) * -2 + 1);

			NormalId nId1 = Math::getClosestObjectNormalId(-faceNormal, c1.rotation);
			Joint* joint = RotateJoint::canBuildJoint(p0, p1, (NormalId)i, nId1);

			if (joint)
				return joint;

			joint = WeldJoint::canBuildJoint(p0, p1, (NormalId)i, nId1);

			if (joint)
				return joint;

			joint = SnapJoint::canBuildJoint(p0, p1, (NormalId)i, nId1);

			if (joint)
				return joint;

			joint = GlueJoint::canBuildJoint(p0, p1, (NormalId)i, nId1);

			if (joint)
				return joint;
		}
		return NULL;
	}

	// True if this pair already covers the same bodies and features.
	inline bool GeoPair::match(Body* _b0, Body* _b1, GeoPairType _pairType, int id0, int id1)
	{
		if (_pairType == POINT_PLANE_PAIR)
		{
			return _b0 == body0 && _b1 == body1 && id0 == pairData.point0ID && id1 == pairData.normalID1;
		}
		else if (_pairType == EDGE_EDGE_PLANE_PAIR)
		{
			return _b0 == body0 && _b1 == body1 && id0 == pairData.normalID0 && id1 == pairData.normalID1;
		}
		else
		{
			return (_b0 == body0 && _b1 == body1 && id0 == pairData.normalID0 && id1 == pairData.normalID1) ||
			       (_b0 == body1 && _b1 == body0 && id0 == pairData.normalID1 && id1 == pairData.normalID0);
		}
	}
	static const IStage::StageType kernelStageType = static_cast<IStage::StageType>(7);

	// their own).
	inline Ball* BallBlockContact::ball()
	{
		return static_cast<Ball*>(ballPrim()->getGeometry());
	}

	inline Block* BallBlockContact::block()
	{
		return static_cast<Block*>(blockPrim()->getGeometry());
	}

	inline Block* BlockBlockContact::block(int i)
	{
		return static_cast<Block*>(getPrimitive(i)->getGeometry());
	}

	// Separating-axis search for the best touching face or edge pair between two blocks.
	bool BlockBlockContact::getBestPlaneEdge(float overlapIgnored)
	{
		float bestPlaneLength = Math::inf();
		float bestEdgeLength = Math::inf();
		float lastPlaneLength = Math::inf();
		int lastFeature[2] = {feature[0], feature[1]};
		bool checkLastFeature =
		    (lastFeature[0] >= 0 && lastFeature[0] < 6) || (lastFeature[1] >= 0 && lastFeature[1] < 6);

		for (int i = cachedBody; i < cachedBody + 2; i++)
		{
			int baseId = i % 2;
			int testId = (i + 1) % 2;

			Body* bBase = getPrimitive(baseId)->getBody();
			Body* bTest = getPrimitive(testId)->getBody();
			const G3D::CoordinateFrame& primPV0 = bBase->getPVUnsafe().position;
			const G3D::CoordinateFrame& primPV1 = bTest->getPVUnsafe().position;
			const G3D::Vector3& eBase = block(baseId)->getExtent();
			const G3D::Vector3& eTest = block(testId)->getExtent();

			G3D::Vector3 rotTransMul = primPV0.pointToObjectSpace(primPV1.translation);

			for (int j = cachedAxis; j < cachedAxis + 3; j++)
			{
				int axisId = j % 3;

				float what = Math::taxiCabMagnitude(primPV0.rotation.getColumn(axisId) * primPV1.rotation * eTest) +
				             eBase[axisId] - fabs(rotTransMul[axisId]);

				if (what > overlapIgnored)
				{
					if (checkLastFeature && lastFeature[baseId] % 3 == axisId)
						lastPlaneLength = what;

					if (what < bestPlaneLength)
					{
						bestPlaneLength = what;
						feature[baseId] = rotTransMul[axisId] > 0.0f ? axisId : axisId + 3;
						feature[testId] = -1;
						cachedBody = baseId;
						cachedAxis = axisId;
						planeContact = true;
					}
				}
				else
				{
					cachedBody = baseId;
					cachedAxis = axisId;
					Contact::contactFeatureMatches++;
					return false;
				}
			}
		}
		Contact::contactFeatureMisses++;

		if (checkLastFeature)
		{
			if (feature[0] != lastFeature[0] || feature[1] != lastFeature[1])
			{
				if (!(bestPlaneLength * 1.01f < lastPlaneLength))
				{
					bestPlaneLength = lastPlaneLength;
					feature[0] = lastFeature[0];
					feature[1] = lastFeature[1];
				}
			}
		}

		const G3D::CoordinateFrame& primPV0 = getPrimitive(0)->getBody()->getPVUnsafe().position;
		const G3D::CoordinateFrame& primPV1 = getPrimitive(1)->getBody()->getPVUnsafe().position;
		const G3D::Vector3& e0 = block(0)->getExtent();
		const G3D::Vector3& e1 = block(1)->getExtent();

		G3D::Vector3 p0p1 = primPV1.translation - primPV0.translation;

		for (int i = 0; i < 3; i++)
		{
			for (int j = 0; j < 3; j++)
			{
				G3D::Vector3 crossAxis = primPV0.rotation.getColumn(i).cross(primPV1.rotation.getColumn(j));
				if (crossAxis.unitize() <= 0.001f)
					return planeContact;

				float p0p1inCrossAxis = crossAxis.dot(p0p1);

				G3D::Vector3 crossAxisMulPV0rot = crossAxis * primPV0.rotation;
				G3D::Vector3 crossAxisMulPV1rot = crossAxis * primPV1.rotation;

				float what = Math::taxiCabMagnitude(crossAxisMulPV1rot * e1) +
				             Math::taxiCabMagnitude(crossAxisMulPV0rot * e0) - fabs(p0p1inCrossAxis);
				if (what > overlapIgnored)
				{
					if (what < bestEdgeLength)
					{
						bestEdgeLength = what;

						if (what * 10.0f < bestPlaneLength)
						{
							if (p0p1inCrossAxis > 0.0f)
							{
								feature[0] = block(0)->getClosestEdge(primPV0.rotation, (NormalId)i, crossAxis) + 6;
								feature[1] = block(1)->getClosestEdge(primPV1.rotation, (NormalId)j, -crossAxis) + 6;
							}
							else
							{
								feature[0] = block(0)->getClosestEdge(primPV0.rotation, (NormalId)i, -crossAxis) + 6;
								feature[1] = block(1)->getClosestEdge(primPV1.rotation, (NormalId)j, crossAxis) + 6;
							}
							planeContact = false;
						}
					}
				}
				else
				{
					return false;
				}
			}
		}
		return true;
	}

	bool BlockBlockContact::computeIsColliding(float overlapIgnored)
	{
		return Primitive::aaBoxCollide(*getPrimitive(0), *getPrimitive(1)) && getBestPlaneEdge(overlapIgnored);
	}

	// Reuses an existing unmatched connector for the same feature pair, or creates one.
	ContactConnector* BlockBlockContact::matchContactConnector(
	    Body* b0, Body* b1, GeoPairType _pairType, int id0, int id1)
	{
		for (int i = 0; i < matched.size(); i++)
		{
			if (!matched[i])
			{
				if (connectors[i]->match(b0, b1, _pairType, id0, id1))
				{
					matched[i] = true;
					Contact::contactPairMatches++;
					connectors[i]->setBody(0, b0);
					connectors[i]->setBody(1, b1);
					return connectors[i];
				}
			}
		}

		Contact::contactPairMisses++;
		ContactConnector* connector = createConnector(b0, b1);
		connectors.append(connector);
		matched.append(true);
		return connector;
	}

	// Sets up a connector for two crossing edges resolved along the contact face.
	void BlockBlockContact::loadGeoPairEdgeEdgePlane(int edgeBody, int planeBody, int edge0, int edge1)
	{
		NormalId edgeNormal0 = block(edgeBody)->getEdgeNormal(edge0);
		NormalId edgeNormal1 = block(planeBody)->getEdgeNormal(edge1);

		ContactConnector* matched = matchContactConnector(getPrimitive(edgeBody)->getBody(),
		    getPrimitive(planeBody)->getBody(), EDGE_EDGE_PLANE_PAIR, edgeNormal0, edgeNormal1);

		matched->setEdgeEdgePlane(block(edgeBody)->getEdgeVertex(edge0),
		    static_cast<Block*>((&prim0)[planeBody]->geometry)->getEdgeVertex(edge1), edgeNormal0, edgeNormal1, planeID,
		    block(edgeBody)->getGridSize()[edgeNormal0 % 3]);
	}

	// Clips a projected quad against a face rectangle and lists the overlap points.
	int BlockBlockContact::intersectRectQuad(G3D::Vector2& planeRect, G3D::Vector2 (&otherQuad)[4])
	{
		bool quadCrossRect[4][4];

		bool quadIn[4] = {true, true, true, true};

		int foundCounter = 0;

		for (int i = 3; i >= 0; i--)
		{
			if (otherQuad[i].y <= planeRect.y)
			{
				quadCrossRect[0][i] = true;
			}
			else
			{
				quadCrossRect[0][i] = false;
				quadIn[i] = false;
			}

			if (otherQuad[i].x >= -planeRect.x)
			{
				quadCrossRect[1][i] = true;
			}
			else
			{
				quadCrossRect[1][i] = false;
				quadIn[i] = false;
			}

			if (otherQuad[i].y >= -planeRect.y)
			{
				quadCrossRect[2][i] = true;
			}
			else
			{
				quadCrossRect[2][i] = false;
				quadIn[i] = false;
			}

			if (otherQuad[i].x <= planeRect.x)
			{
				quadCrossRect[3][i] = true;
			}
			else
			{
				quadCrossRect[3][i] = false;
				quadIn[i] = false;
			}
		}

		for (int i = 3; i >= 0; i--)
		{
			if (quadIn[i])
			{
				loadGeoPairPointPlane(bOther, bPlane, i, otherPlaneID, planeID);
				foundCounter++;
			}
		}

		if (foundCounter == 4)
			return foundCounter;
		else
		{
			bool rectCrossQuad[4][4];
			G3D::Vector2 rect[4];
			rect[0] = G3D::Vector2(planeRect.x, planeRect.y);
			rect[1] = G3D::Vector2(-planeRect.x, planeRect.y);
			rect[2] = G3D::Vector2(-planeRect.x, -planeRect.y);
			rect[3] = G3D::Vector2(planeRect.x, -planeRect.y);

			bool rectIn[4] = {true, true, true, true};

			for (int i = 3; i >= 0; i--)
			{
				G3D::Vector2& current = otherQuad[i];
				G3D::Vector2& currentO = otherQuad[(i + 3) % 4];
				for (int j = 0; j < 4; j++)
				{
					G3D::Vector2 math1 = rect[j] - current;
					G3D::Vector2 math2 = currentO - current;

					if ((math2.x * math1.y) - (math2.y * math1.x) >= 0.0f)
					{
						rectCrossQuad[i][j] = true;
					}
					else
					{
						rectCrossQuad[i][j] = false;
						rectIn[j] = false;
					}
				}
			}

			int wasZero = foundCounter == 0;

			for (int i = 0; i < 4; i++)
			{
				if (rectIn[i])
				{
					loadGeoPairPointPlane(bPlane, bOther, i, planeID, otherPlaneID);
					foundCounter++;
				}
			}

			if (wasZero && foundCounter == 4)
				return foundCounter;
			else
			{
				for (int i = 0; i < 4; i++)
				{
					for (int j = 3; j >= 0; j--)
					{
						if (quadCrossRect[i][j] != quadCrossRect[i][(j + 3) % 4] &&
						    rectCrossQuad[j][i] != rectCrossQuad[j][(i + 1) % 4])
						{
							loadGeoPairEdgeEdgePlane(bOther, bPlane,
							    block(bOther)->faceVertexToEdge(otherPlaneID, (j + 3) % 4),
							    block(bPlane)->faceVertexToEdge(planeID, i));
							foundCounter++;
						}
					}
				}
				return foundCounter;
			}
		}
	}

	// Picks the reference face and builds contact points against the other block.
	int BlockBlockContact::computePlaneContact()
	{
		if (feature[0] >= 0)
		{
			planeID = (NormalId)feature[0];
			bPlane = 0;
			bOther = 1;
		}
		else
		{
			planeID = (NormalId)feature[1];
			bPlane = 1;
			bOther = 0;
		}
		const G3D::CoordinateFrame& otherFrame = getPrimitive(bOther)->getBody()->getPVUnsafe().position;
		const G3D::CoordinateFrame& planeFrame = getPrimitive(bPlane)->getBody()->getPVUnsafe().position;
		G3D::CoordinateFrame otherToPlane = planeFrame.inverse() * otherFrame;
		Block& otherBlock = *block(bOther);
		Block& planeBlock = *block(bPlane);
		G3D::Vector3 n = Math::getWorldNormal(planeID, planeFrame);
		otherPlaneID = Math::getClosestObjectNormalId(-n, otherFrame.rotation);
		G3D::Vector2 planeRect = planeBlock.getProjectedVertex(*planeBlock.getFaceVertex(planeID, 0), planeID);
		G3D::Vector2 otherQuad[4];
		for (int i = 0; i < 4; i++)
		{
			const G3D::Vector3& v = *otherBlock.getFaceVertex(otherPlaneID, i);
			G3D::Vector3 world = otherToPlane.pointToWorldSpace(v);
			otherQuad[i] = otherBlock.getProjectedVertex(world, planeID);
		}
		return intersectRectQuad(planeRect, otherQuad);
	}

	// Updates block-block connectors and reports whether they are touching.
	bool BlockBlockContact::stepContact()
	{
		if (Primitive::aaBoxCollide(*getPrimitive(0), *getPrimitive(1)) && getBestPlaneEdge(0.0f))
			separation = -1.0f;
		else
			separation = 1e9f;
		updateConnectors();
		return separation <= 0.0f;
	}

	// own).
	inline Ball* BallBallContact::ball(int i)
	{
		return static_cast<Ball*>(getPrimitive(i)->getGeometry());
	}

	// True if two balls overlap by more than the allowed amount.
	bool BallBallContact::computeIsColliding(float overlapIgnored)
	{
		float b0Radius = ball(0)->getRadius();
		float b1Radius = ball(1)->getRadius();

		G3D::Vector3 delta = getPrimitive(1)->getBody()->getPVUnsafe().position.translation -
		                     getPrimitive(0)->getBody()->getPVUnsafe().position.translation;
		float b0b1RadiusSum = b0Radius + b1Radius;

		if (b0b1RadiusSum > Math::longestVector3Component(delta))
			return delta.magnitude() < (b0b1RadiusSum - overlapIgnored);
		else
			return false;
	}

	// Creates or updates the single connector between two colliding balls.
	bool BallBallContact::stepContact()
	{
		if (BallBallContact::computeIsColliding(0.0f))
		{
			if (inStage(kernelStageType))
			{
				if (!ballBallConnector)
					ballBallConnector = createConnector(getPrimitive(0)->getBody(), getPrimitive(1)->getBody());

				ballBallConnector->setBallBall(ball(0)->getRadius(), ball(1)->getRadius());
			}
			return true;
		}
		else
		{
			deleteAllConnectors();
		}

		return false;
	}

	Contact::Contact(Primitive* prim0, Primitive* prim1)
	    : Edge(prim0, prim1),
	      lastContactStep(-1),
	      steppingIndex(-1),
	      jointK(0),
	      elasticJointK(0),
	      kFriction(0)
	{
	}

	// Removes a connector from the kernel and frees it.
	void Contact::deleteConnector(ContactConnector*& c)
	{
		getKernel()->removeConnector(c);
		delete c;
		c = NULL;
	}

	// Ball-block overlap test that discards the extra detail.
	bool BallBlockContact::computeIsColliding(float overlapIgnored)
	{
		int onBorder;
		G3D::Vector3int16 clip;
		G3D::Vector3 projectionInBlock;
		return computeIsColliding(onBorder, clip, projectionInBlock, overlapIgnored);
	}

	// Recomputes friction and stiffness from the two parts' material values.
	void Contact::onPrimitiveContactParametersChanged()
	{
		Primitive* prim0 = getPrimitive(0);
		Primitive* prim1 = getPrimitive(1);

		kFriction = std::min(prim0->getFriction(), prim1->getFriction());
		float elasticity = std::min(prim0->getElasticity(), prim1->getElasticity());

		jointK = std::min(prim0->getJointK(), prim1->getJointK());
		elasticJointK = Constants::getElasticMultiplier(elasticity) * jointK;
	}

	int Contact::contactPairMatches;
	int Contact::contactPairMisses;
	int Contact::contactFeatureMatches;
	int Contact::contactFeatureMisses;

	// Fraction of connector matches that reused an old connector, or -1 with no data.
	float BlockBlockContact::contactPairHitRatio()
	{
		int sum = contactPairMatches + contactPairMisses;
		if (sum == 0)
			return -1.0f;
		else
			return (float)contactPairMatches / sum;
	}

	// Fraction of feature checks that matched, or -1 with no data.
	float BlockBlockContact::contactFeatureHitRatio()
	{
		int n = contactFeatureMatches + contactFeatureMisses;
		if (n == 0)
			return -1.0f;
		return (float)contactFeatureMatches / n;
	}

	// Creates a connector between two bodies and adds it to the kernel.
	ContactConnector* Contact::createConnector(Body* b0, Body* b1)
	{
		ContactConnector* answer = new ContactConnector(jointK, elasticJointK, kFriction);
		answer->setBody(0, b0);
		answer->setBody(1, b1);
		getKernel()->insertConnector(answer);
		return answer;
	}

	// Steps the contact and reports new touches.
	bool Contact::step(int uiStepId)
	{
		bool result = stepContact();
		if (result)
		{
			if (lastContactStep == -1)
				Primitive::onNewTouch(getPrimitive(0), getPrimitive(1));
			lastContactStep = uiStepId;
		}
		else if (lastContactStep < uiStepId)
		{
			lastContactStep = -1;
		}
		return result;
	}

	// True if the parts are within a margin of touching but do not overlap.
	bool Contact::computeIsAdjacent(float spaceAllowed)
	{
		if (computeIsColliding(spaceAllowed))
			return false;
		else
			return computeIsColliding(-spaceAllowed);
	}

	// their own).

	// Tests a ball against a block and returns where on the block it touches.
	bool BallBlockContact::computeIsColliding(
	    int& onBorder, G3D::Vector3int16& clip, G3D::Vector3& projectionInBlock, float overlapIgnored)
	{
		Primitive* ballPrimitive = ballPrim();
		Primitive* blockPrimitive = blockPrim();

		if (Primitive::aaBoxCollide(*ballPrimitive, *blockPrimitive))
		{
			Body* ballBody = ballPrimitive->getBody();
			Body* blockBody = blockPrimitive->getBody();

			const PV& ballPV = ballBody->getPVUnsafe();
			const PV& blockPV = blockBody->getPVUnsafe();

			G3D::Vector3 blockToBall = ballPV.position.translation - blockPV.position.translation;

			projectionInBlock = blockPV.position.rotation.transpose() * blockToBall;

			block()->projectToFace(projectionInBlock, clip, onBorder);

			G3D::Vector3 blockPtWorld = blockPV.position.pointToWorldSpace(projectionInBlock);

			return (blockPtWorld - ballPV.position.translation).magnitude() < ball()->getRadius() - overlapIgnored;
		}

		return false;
	}

	// Creates or updates the connector for a ball touching a block.
	bool BallBlockContact::stepContact()
	{
		G3D::Vector3int16 clip(0, 0, 0);
		G3D::Vector3 projectionInBlock(0.0f, 0.0f, 0.0f);
		int onBorder;

		if (BallBlockContact::computeIsColliding(onBorder, clip, projectionInBlock, 0.0f))
		{
			if (inStage(kernelStageType))
			{
				if (!ballBlockConnector)
					ballBlockConnector = createConnector(ballPrim()->getBody(), blockPrim()->getBody());

				const G3D::Vector3* offset;
				NormalId normId;
				GeoPairType ballInsideType;

				if (onBorder)
					ballInsideType = block()->getBallBlockInfo(onBorder, clip, offset, normId);
				else
					ballInsideType = block()->getBallInsideInfo(projectionInBlock, offset, normId);

				ballBlockConnector->setBallBlock(ball()->getRadius(), offset, normId, ballInsideType);
			}
			return true;
		}
		else
		{
			deleteAllConnectors();
		}

		return false;
	}

	// Sets up a connector for a block corner against a face.
	void BlockBlockContact::loadGeoPairPointPlane(
	    int pointBody, int planeBody, int pointID, NormalId pointFaceID, NormalId planeFaceID)
	{
		ContactConnector* matched = matchContactConnector(getPrimitive(pointBody)->getBody(),
		    getPrimitive(planeBody)->getBody(), POINT_PLANE_PAIR, pointID, planeFaceID);

		matched->getGeoPair().setPointPlane(planeFaceID, pointID,
		    static_cast<Block*>(getPrimitive(pointBody)->getGeometry())->getFaceVertex(pointFaceID, pointID),
		    static_cast<Block*>(getPrimitive(planeBody)->getGeometry())->getFaceVertex(planeFaceID, 0));
	}

	// Sets up a connector between two block edges.
	void BlockBlockContact::loadGeoPairEdgeEdge(int b0, int b1, int edge0, int edge1)
	{
		NormalId edgeNormal0 = block(b0)->getEdgeNormal(edge0);
		NormalId edgeNormal1 = block(b1)->getEdgeNormal(edge1);

		Body* body1 = getPrimitive(b1)->getBody();
		Body* body0 = getPrimitive(b0)->getBody();
		ContactConnector* matched = matchContactConnector(body0, body1, EDGE_EDGE_PAIR, edgeNormal0, edgeNormal1);

		const G3D::Vector3* offset1 = static_cast<Block*>((&prim0)[b1]->geometry)->getEdgeVertex(edge1);
		const G3D::Vector3* offset0 = static_cast<Block*>((&prim0)[b0]->geometry)->getEdgeVertex(edge0);
		matched->setEdgeEdge(offset0, offset1, edgeNormal0, edgeNormal1);
	}
}

#pragma float_control(precise, on, push)

namespace RBX
{
	// Initialises the cached separation and feature state.
	BlockBlockContact::BlockBlockContact(Primitive* p0, Primitive* p1) : Contact(p0, p1)
	{
		separation = 1e9f;
		feature[0] = -1;
		feature[1] = -1;
		cachedBody = 0;
		cachedAxis = 0;
		separatingAxisId = 0;
		separatingBodyId = 0;
	}

	int BlockBlockContact::numConnectors() const
	{
		return connectors.size();
	}

	ContactConnector* BlockBlockContact::getConnector(int i)
	{
		return connectors[i];
	}

	void BlockBlockContact::deleteAllConnectors()
	{
		for (int i = 0; i < connectors.size(); ++i)
		{
			ContactConnector*& c = connectors[i];
			getKernel()->removeConnector(c);
			delete c;
			c = NULL;
		}
		connectors.fastClear();
		matched.fastClear();
	}

	// From the last connector down, removes every connector whose GeoPair was not matched.
	void BlockBlockContact::deleteUnmatchedConnectors()
	{
		for (int i = connectors.size() - 1; i >= 0; i--)
		{
			if (!matched[i] || !connectors[i]->isGeoPairWithinTolerance())
			{
				ContactConnector* connector = connectors[i];
				connectors.fastRemove(i);
				matched.fastRemove(i);
				getKernel()->removeConnector(connector);
				delete connector;
			}
		}
	}

	// Rebuilds connectors for the current contact and deletes the unused ones.
	void BlockBlockContact::updateConnectors()
	{
		if (separation <= 0.0f)
		{
			if (inStage((IStage::StageType)7))
			{
				matched.resize(connectors.size(), false);
				for (int i = 0; i < connectors.size(); ++i)
					matched[i] = false;

				if (planeContact)
					computePlaneContact();
				else
					loadGeoPairEdgeEdge(0, 1, feature[0] - 6, feature[1] - 6);

				deleteUnmatchedConnectors();
			}
		}
		else
		{
			deleteAllConnectors();
			feature[0] = -1;
			feature[1] = -1;
		}
	}
}
#pragma float_control(pop)

namespace RBX
{
	// Clears the point and connector slots.
	void MultiJoint::init(int numBreaking)
	{
		numBreakingConnectors = numBreaking;
		numConnector = 0;

		for (int i = 0; i < 4; i++)
		{
			point[(i * 2)] = NULL;
			point[(i * 2) + 1] = NULL;
			connector[i] = NULL;
		}
	}

	MultiJoint::MultiJoint(int numBreaking) : Joint()
	{
		init(numBreaking);
	}

	MultiJoint::MultiJoint(Primitive* p0, Primitive* p1, const G3D::CoordinateFrame& jointCoord0,
	    const G3D::CoordinateFrame& jointCoord1, int numBreaking)
	    : Joint(p0, p1, jointCoord0, jointCoord1)
	{
		init(numBreaking);
	}

	MultiJoint::~MultiJoint() {}

	void MultiJoint::putInKernel(Kernel* _kernel)
	{
		IPipelined::putInKernel(_kernel);
	}

	// Stores a connector and its points and adds it to the physics kernel.
	void MultiJoint::addToMultiJoint(Point* point0, Point* point1, Connector* _connector)
	{
		point[(numConnector * 2)] = point0;
		point[(numConnector * 2) + 1] = point1;
		connector[numConnector] = _connector;

		getKernel()->insertConnector(_connector);
		++numConnector;
	}

	Point* MultiJoint::getPoint(int id)
	{
		return point[id];
	}

	// Removes and frees all connectors and points.
	void MultiJoint::removeFromKernel()
	{
		for (int i = 0; i < numConnector; i++)
		{
			getKernel()->removeConnector(connector[i]);
			delete connector[i];

			getKernel()->deletePoint(point[(i * 2)]);
			getKernel()->deletePoint(point[(i * 2) + 1]);
			point[(i * 2)] = NULL;
			point[(i * 2) + 1] = NULL;
			connector[i] = NULL;
		}

		numConnector = 0;

		IPipelined::removeFromKernel();
	}

	// Reports whether any breakable connector has broken.
	bool MultiJoint::isBroken() const
	{
		for (int i = 0; i < numBreakingConnectors; i++)
		{
			if (connector[i]->getBroken())
				return true;
		}

		return false;
	}

	float MultiJoint::getJointK()
	{
		return std::min(getPrimitive(0)->getJointK(), getPrimitive(1)->getJointK());
	}
}
