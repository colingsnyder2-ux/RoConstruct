// GuiBuilder.cpp
// In-game GUI: builds the menus, HUD panels, chat menu and stats overlays.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "gui/EquationDisplay.h"
#include "Network/Client2008.h"
#include "gui/WidgetChat.h"
#include "util/Sound.h"
#include "GuiHud2008/GuiBuilder2008.h"
#include "gui/HealthHud.h"
#include "gui/ScoreHud.h"
#include "gui/ChatOutput.h"
#include "gui/WidgetMenuItem.h"
#include "gui/ArrowPanel.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8tree/ServiceFind.h"

namespace RBX
{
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
			std::string value = evaluator->evaluate(equation); // a named local (EH state 0 at 006569cc)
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
}
