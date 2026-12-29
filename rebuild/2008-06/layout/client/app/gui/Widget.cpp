// Widget.cpp
// Base GUI widget: mouse event routing and hover/pressed drawing.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
#include "v8tree/ServiceFind.h"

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
