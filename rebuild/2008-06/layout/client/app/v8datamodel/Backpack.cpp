// Backpack.cpp
// StarterPackService, Backpack, LocalBackpack, BackpackItem, Hopper, and HopperBin.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "ViewNew/PartChunk.h"
#include "RenderLib/ViewBase.h"
#include "script/ScriptContext.h"
#include "util/Sound.h"
#include "AppDraw/DrawAdorn.h"
#include "RenderLib/TextureProxy.h"
#include "v8tree/ServiceFind.h"
#include "v8datamodel/SpecialShape.h"
#include "v8datamodel/Lighting.h"
#include "v8datamodel/Sky.h"
#include "v8datamodel/Sparkles.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/Flag.h"
#include "v8datamodel/DebrisService.h"
#include "humanoid/Humanoid.h"
#include "Network/Players.h"
#include "v8datamodel/SpawnLocation.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/ForceField.h"
#include "v8datamodel/Seat.h"
#include "v8world/Assembly.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/Feature.h"
#include "AppDraw/Draw.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Visit.h"
#include "v8datamodel/GameSettings.h"
#include "reflection/Metadata.h"
#include "v8datamodel/Mouse.h"
#include "v8datamodel/Backpack.h"
#include "tool/DragUtilities.h"
#include "v8datamodel/ScriptMouseCommand.h"
#include "StandardVerbs.h"
#include "tool/DecalTool.h"
#include "v8datamodel/LocalBackpack.h"
#include "v8datamodel/DataModel.h"

namespace RBX
{
	namespace Soundscape { class SoundId; }
	namespace Reflection
	{
		template<> inline const Type& Type::singleton<TextureId>() { return Type::singleton<ContentId>(); }
		template<> inline const Type& Type::singleton<Soundscape::SoundId>() { return Type::singleton<ContentId>(); }
	}

	const char sLegacyHopperService[] = "Hopper";

	const char sStarterPackService[] = "StarterPack";

	const char sHopperBin[] = "HopperBin";

	const char sBackpackItem[] = "BackpackItem";

	extern Reflection::SignalDesc<HopperBin, void(boost::shared_ptr<Instance>)> desc_Selected;
	extern Reflection::PropDescriptor<BackpackItem, TextureId> desc_TextureId;

	// Draws the starter pack items with a caption explaining them.
	void StarterPackService::render2d(Adorn* adorn)
	{
		TopMenuBar::render2d(adorn);

		if (findFirstChildOfType<BackpackItem>())
		{
			Adorn* a = adorn;
			G3D::Rect2D viewPort = a->getViewport();
			int fontSize = GuiRoot::normalizedFontSize(12);
			G3D::Vector2 pos2d = viewPort.x0y1() + G3D::Vector2(4.0f, -4.0f);

			a->drawFont2D("StarterPack - these items will be given to each new player", pos2d, fontSize,
			    G3D::Color3::white(), G3D::Color4::zero(), Adorn::XALIGN_LEFT, Adorn::YALIGN_BOTTOM,
			    Adorn::PROPORTIONAL_SPACING);
		}
	}

	// Sets the item's icon texture and requests a redraw.
	void BackpackItem::setTextureId(const TextureId& value)
	{
		if (value != textureId)
		{
			textureId = value;

			Workspace* workspace = ServiceProvider::find<Workspace>(this);
			if (workspace)
				workspace->raiseDrawChanged();

			raisePropertyChanged(desc_TextureId);
		}
	}

	// Installs a script mouse command and fires Selected with its mouse.
	void HopperBin::onSelectScript()
	{
		Workspace* workspace = ServiceProvider::find<Workspace>(this);
		if (workspace)
		{
			ScriptMouseCommand* command = new ScriptMouseCommand(workspace);
			workspace->setMouseCommand(command);
			desc_Selected.fire(this, command->getMouse());
		}
	}

	// Runs the built-in tool verb that matches the bin type.
	void HopperBin::onSelectCommand()
	{
		DataModel* root = static_cast<DataModel*>(getRootAncestor());

		std::string command = Reflection::EnumDesc<BinType>::singleton().convertToString(binType) + "Tool";

		Verb* verb = root->getVerb(command);

		if (verb->isEnabled())
		{
			Workspace* workspace = ServiceProvider::find<Workspace>(this);
			if (workspace)
				verb->doIt(&workspace->getDataState());
		}
	}

	// Sets the texture from a legacy texture name under Textures.
	void HopperBin::setLegacyTextureName(const std::string& value)
	{
		// The TextureId is a named local so the temporaries die before the call.
		TextureId textureId = ContentId::fromAssets("Textures\\" + value + ".png");
		setTextureId(textureId);
	}

	// INFERRED: the text is turned into a string before the enum's Name lookup.
	template<class Enum>
	static inline bool convertEnumText(const Reflection::EnumDesc<Enum>& desc, const char* text, Enum& value)
	{
		return desc.convertToValue(Name::lookup(text), value);
	}

	// Sets the bin type from legacy command text, defaulting to Script.
	void HopperBin::setLegacyCommand(const std::string& text)
	{
		BinType newBinType;

		if (!convertEnumText(Reflection::EnumDesc<BinType>::singleton(), text.c_str(), newBinType))
		{
			newBinType = SCRIPT_BIN;
		}

		setBinType(newBinType);
	}

	Reflection::PropDescriptor<BackpackItem, TextureId> desc_TextureId("TextureId", "Data", &BackpackItem::getTextureId,
	    &BackpackItem::setTextureId, Reflection::PropertyDescriptor::STANDARD);
	Reflection::EnumPropDescriptor<HopperBin, HopperBin::BinType> desc_BinType(
	    "BinType", "Data", &HopperBin::getBinType, &HopperBin::setBinType, Reflection::PropertyDescriptor::STANDARD);
	Reflection::SignalDesc<HopperBin, void(boost::shared_ptr<Instance>)> desc_Selected("Selected", "mouse");
	static Reflection::SignalDesc<HopperBin, void(void)> desc_Deselected("Deselected");
	static Reflection::PropDescriptor<HopperBin, std::string> desc_legacyCommand(
	    "Command", "Data", NULL, &HopperBin::setLegacyCommand, Reflection::PropertyDescriptor::LEGACY);
	static Reflection::PropDescriptor<HopperBin, std::string> desc_legacyTextureName(
	    "TextureName", "Data", NULL, &HopperBin::setLegacyTextureName, Reflection::PropertyDescriptor::LEGACY);

	// Registers the HopperBin type names.
	Reflection::EnumDesc<HopperBin::BinType>::EnumDesc() : EnumDescriptor("BinType", typeid(HopperBin::BinType))
	{
		addPair(HopperBin::SCRIPT_BIN, "Script");
		addPair(HopperBin::GAME_TOOL, "GameTool");
		addPair(HopperBin::GRAB_TOOL, "Grab");
		addPair(HopperBin::CLONE_TOOL, "Clone");
		addPair(HopperBin::HAMMER_TOOL, "Hammer");
		addPair(HopperBin::SLINGSHOT_TOOL, "Slingshot");
		addPair(HopperBin::ROCKET_TOOL, "Rocket");
		addPair(HopperBin::LASER_TOOL, "Laser");
	}

	const TextureId BackpackItem::getTextureId() const
	{
		return textureId;
	}

	G3D::Vector2 BackpackItem::getSize() const
	{
		float width = GuiRoot::toPixelSize(G3D::Vector2(10.0f, 10.0f)).x;
		return G3D::Vector2(width, width);
	}

	bool Hopper::askAddChild(const Instance* instance) const
	{
		return dynamic_cast<const BackpackItem*>(instance) != NULL;
	}

	bool Hopper::askSetParent(const Instance* instance) const
	{
		return true;
	}

	// Draws the backpack slot with its number, icon and label.
	void BackpackItem::render2d(Adorn* adorn)
	{
		bool overlay = false;
		Workspace* workspace = ServiceProvider::find<Workspace>(this);
		if (workspace && workspace->imageServerViewHack)
			overlay = true;
		Rect rect = overlay ? Rect(GuiRoot::getCanvasSize()) : getMyRect();
		int fontSize = GuiRoot::normalizedFontSize(12);

		float side = rect.size().x * 0.2f;
		Rect numberRect =
		    Rect::fromLowSize(G3D::Vector2(rect.low.x + 2, rect.high.y - 2 - side), G3D::Vector2(side, side));
		if (!overlay)
			adorn->rect2d(rect.toRect2D(), translucentBackdrop());
		if (isEnabled())
		{
			adorn->rect2d(numberRect.toRect2D(), G3D::Color3::gray());
			{
				G3D::Color4 fontColor(G3D::Color3::white());
				int number = (getParent() ? getParent()->findChildIndex(this) : -1) + 1;
				adorn->drawFont2D(StringConverter<int>::convertToString(number), numberRect.center(), fontSize,
				    fontColor, G3D::Color4::zero(), Adorn::XALIGN_CENTER, Adorn::YALIGN_CENTER,
				    Adorn::PROPORTIONAL_SPACING);
			}
		}

		if (drawSelected())
			adorn->outlineRect2d(rect.toRect2D(), 3, G3D::Color3::green());
		if (guiImageDraw.setImage(adorn, textureId))
			guiImageDraw.render2d(adorn, isEnabled() || overlay, rect.inset(fontSize), widgetState);
		else
			Widget::render2d(adorn);
	}

	bool BackpackItem::askSetParent(const Instance* instance) const
	{
		return true;
	}

	bool BackpackItem::askAddChild(const Instance* instance) const
	{
		return true;
	}

	Hopper::Hopper()
	{
		yLocation = Rect::BOTTOM;
	}

	bool BackpackItem::isEnabled()
	{
		return getParent() && dynamic_cast<Backpack*>(getParent()) != NULL;
	}

	LegacyHopperService::~LegacyHopperService() {}

	// Moves legacy hopper contents into the starter pack, then removes itself.
	void LegacyHopperService::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (newProvider)
		{
			StarterPackService* starterPack = ServiceProvider::find<StarterPackService>(newProvider);
			while (numChildren() > 0)
				getChild(0)->setParent(starterPack);
			setParent(NULL);
		}
	}

	StarterPackService::StarterPackService()
	{
		setName(sStarterPackService);
	}

	LegacyHopperService::LegacyHopperService()
	{
		setName(sLegacyHopperService);
	}

	// Selects the bin, running its script or tool; clicking again deselects.
	void HopperBin::onLocalClicked()
	{
		if (!active)
		{
			active = true;
			if (binType == SCRIPT_BIN)
				onSelectScript();
			else
				onSelectCommand();
		}
		else
		{
			onLocalOtherClicked();
		}
	}

	// Deselects the bin when another one is clicked.
	void HopperBin::onLocalOtherClicked()
	{
		if (active)
		{
			if (binType == SCRIPT_BIN)
				desc_Deselected.fire(this);
			active = false;
			if (Workspace* workspace = ServiceProvider::find<Workspace>(this))
				workspace->setDefaultMouseCommand();
		}
	}

	HopperBin::HopperBin() : binType(SCRIPT_BIN), active(false)
	{
		setName("HopperBin");
	}

	const char sBackpack[] = "Backpack";

	// Changes the tool type and, for built-in tools, sets the matching icon texture name.
	void HopperBin::setBinType(const BinType value)
	{
		if (value != binType)
		{
			binType = value;
			raisePropertyChanged(desc_BinType);
			if (binType != SCRIPT_BIN)
			{
				std::string name = Reflection::EnumDesc<BinType>::singleton().convertToString(binType);
				setLegacyTextureName(name);
			}
		}
	}

	Backpack::Backpack()
	{
		setName("Backpack");
	}

	// Decides if this backpack should run a script, based on script type and local or server side.
	IScriptOwner* Backpack::scriptShouldRun(Script* script)
	{
		Workspace* workspace = ServiceProvider::find<Workspace>(this);
		if (workspace)
		{
			bool isLocalBackpack = getParent() == Network::Players::findLocalPlayer(this);
			bool backend = Network::Players::backendProcessing(this, true);
			bool isLocalScript = dynamic_cast<LocalScript*>(script) != NULL;
			bool inHopperBin = dynamic_cast<HopperBin*>(script->getParent()) != NULL;

			if (!isLocalScript)
			{
				if (!(inHopperBin && isLocalBackpack) && !backend)
					return NULL;
			}
			else if (!isLocalBackpack)
				return NULL;
			return workspace;
		}
		return NULL;
	}

	// Throws if called on a client that is not also the server.
	static void checkRunPermissions(Instance* instance)
	{
		if (Network::Players::clientIsPresent(instance, true) && !Network::Players::serverIsPresent(instance, true))
		{
			std::string message("Insufficinet permissions");
			throw std::runtime_error(message);
		}
	}

	LocalBackpack::LocalBackpack() : lastRemovedIndex(-1)
	{
		yLocation = Rect::BOTTOM;
	}

	const char sLocalBackpackItem[] = "LocalBackpackItem";
	const char sLocalBackpack[] = "LocalBackpack";

	LocalBackpackItem::LocalBackpackItem() {}

	G3D::Vector2 LocalBackpackItem::getSize() const
	{
		float width = GuiRoot::toPixelSize(G3D::Vector2(10.0f, 10.0f)).x;
		return G3D::Vector2(width, width);
	}

	// Draws a local backpack slot with its number and tool image.
	void LocalBackpackItem::render2d(Adorn* adorn)
	{
		int fontSize = GuiRoot::normalizedFontSize(12);
		Rect rect = getMyRect();
		float side = rect.size().x * 0.2f;
		Rect numberRect =
		    Rect::fromLowSize(G3D::Vector2(rect.low.x + 2.0f, rect.high.y - 2.0f - side), G3D::Vector2(side, side));
		adorn->rect2d(rect.toRect2D(), translucentBackdrop());
		adorn->rect2d(numberRect.toRect2D(), G3D::Color3::gray());
		{
			G3D::Color4 fontColor(G3D::Color3::white());
			int number = getParent()->findChildIndex(this) + 1;
			adorn->drawFont2D(StringConverter<int>::convertToString(number), numberRect.center(), fontSize, fontColor,
			    G3D::Color4::clear(), Adorn::XALIGN_CENTER, Adorn::YALIGN_CENTER, Adorn::PROPORTIONAL_SPACING);
		}
		if (myItem.get())
		{
			if (myItem->drawSelected())
				adorn->outlineRect2d(rect.toRect2D(), 3.0f, G3D::Color3::green());
			if (guiImageDraw.setImage(adorn, myItem->getTextureId()))
			{
				Rect imageRect(rect);
				imageRect.low.x = rect.low.x + fontSize;
				imageRect.low.y = rect.low.y + fontSize;
				imageRect.high.x = rect.high.x - fontSize;
				imageRect.high.y = rect.high.y - fontSize;
				guiImageDraw.render2d(adorn, myItem->drawEnabled(), imageRect, widgetState);
			}
			else
			{
				setName(myItem->getName());
				Widget::render2d(adorn);
			}
		}
		else
		{
			Widget::render2d(adorn);
		}
	}

	void LocalBackpackItem::onClick(const GuiEvent& event)
	{
		static_cast<LocalBackpack*>(getParent())->onClick(this);
	}

	void LocalBackpackItem::setItem(BackpackItem* item)
	{
		myItem = shared_from(item);
	}

	LocalBackpack::~LocalBackpack()
	{
		clearAll();
	}

	void LocalBackpack::onClick(LocalBackpackItem* clickedItem)
	{
		pendingClick = shared_from(clickedItem->getItem());
	}

	// Clicks the backpack item for a number key.
	bool LocalBackpack::onKey(int key)
	{
		if (key <= numChildren())
		{
			onClick(static_cast<LocalBackpackItem*>(getChild(key - 1)));
			return true;
		}
		return false;
	}

	// Processes a pending click by updating the matching backpack items.
	void LocalBackpack::onHeartbeat()
	{
		if (pendingClick.get())
		{
			boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > c = children.read();
			if (c)
			{
				for (std::vector<boost::shared_ptr<Instance> >::const_iterator iter = c->begin(); iter != c->end();
				    ++iter)
				{
					LocalBackpackItem* item = static_cast<LocalBackpackItem*>(iter->get());
					if (item->getItem() != pendingClick.get())
						item->getItem()->onLocalOtherClicked();
				}
			}
			pendingClick->onLocalClicked();
			pendingClick.reset();
		}
	}

	// Stops watching the local character.
	void LocalBackpack::clearLocalCharacter()
	{
		if (localCharacter)
		{
			Notifier<Instance, DescendantAdded>::disconnect(localCharacter, this);
			Notifier<Instance, DescendantRemoving>::disconnect(localCharacter, this);
			localCharacter.reset();
		}
	}

	// Clears the slots and stops watching the local player.
	void LocalBackpack::clearLocalPlayer()
	{
		removeAllChildren();
		if (localPlayer)
		{
			Notifier<Instance, ChildAdded>::disconnect(localPlayer, this);
			Notifier<Instance, ChildRemoved>::disconnect(localPlayer, this);
			Notifier<Network::Player, Network::CharacterAdded>::disconnect(localPlayer, this);
			Notifier<Network::Player, Network::CharacterRemoving>::disconnect(localPlayer, this);
			localPlayer.reset();
		}
	}

	// Clears the slots and stops watching the backpack.
	void LocalBackpack::clearLocalBackpack()
	{
		removeAllChildren();
		if (localBackpack)
		{
			Notifier<Instance, ChildAdded>::disconnect(localBackpack, this);
			Notifier<Instance, ChildRemoved>::disconnect(localBackpack, this);
			localBackpack.reset();
		}
		lastRemovedIndex = -1;
	}

	// Drops every listener on character, player, backpack and player list.
	void LocalBackpack::clearAll()
	{
		clearLocalCharacter();
		clearLocalPlayer();
		clearLocalBackpack();
		if (players)
		{
			players->Notifier<Instance, ChildAdded>::removeListener(this);
			Notifier<Instance, ChildRemoved>::disconnect(players, this);
			players.reset();
		}
	}

	// Watches the new character for tools added or removed.
	void LocalBackpack::onLocalCharacterAdded(Instance* added)
	{
		localCharacter = shared_from(added);
		Notifier<Instance, DescendantAdded>::connect(localCharacter, this);
		Notifier<Instance, DescendantRemoving>::connect(localCharacter, this);
	}

	// Watches the local player for children and character changes.
	void LocalBackpack::onLocalPlayerAdded(Network::Player* added)
	{
		localPlayer = shared_from(added);
		Notifier<Instance, ChildAdded>::connect(localPlayer, this);
		Notifier<Instance, ChildRemoved>::connect(localPlayer, this);
		Notifier<Network::Player, Network::CharacterAdded>::connect(localPlayer, this);
		Notifier<Network::Player, Network::CharacterRemoving>::connect(localPlayer, this);
	}

	// Watches the backpack for items.
	void LocalBackpack::onLocalBackpackAdded(Backpack* added)
	{
		localBackpack = shared_from(added);
		Notifier<Instance, ChildAdded>::connect(localBackpack, this);
		Notifier<Instance, ChildRemoved>::connect(localBackpack, this);
	}

	// Rebuilds listeners when the object moves between service providers.
	void LocalBackpack::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (oldProvider)
			clearAll();
		if (newProvider)
		{
			players = shared_from(ServiceProvider::create<Network::Players>(this));
			Notifier<Instance, ChildAdded>::connect(players, this);
			Notifier<Instance, ChildRemoved>::connect(players, this);
		}
	}

	// Removes the slot that shows an item and forgets a pending click on it.
	void LocalBackpack::removeBackpackItem(BackpackItem* item)
	{
		for (size_t i = 0; i < numChildren(); ++i)
			{
				LocalBackpackItem* localItem = static_cast<LocalBackpackItem*>(getChild(i));
				if (localItem->getItem() == item)
				{
					lastRemovedIndex = i;
					localItem->setParent(NULL);
					if (item == pendingClick.get())
						pendingClick.reset();
					return;
				}
			}
		RBXASSERT(false); // every item has a slot
	}

	// Adds a slot for an item, reusing the position of the last removed one.
	void LocalBackpack::insertBackpackItem(BackpackItem* item)
	{
		boost::shared_ptr<LocalBackpackItem> localItem = Creatable<Instance>::create<LocalBackpackItem>();
		localItem->setParent(this);
		int last = (int)numChildren() - 1;
		int insertAt = lastRemovedIndex >= 0 ? std::min(lastRemovedIndex, last) : last;
		for (int i = last; i > insertAt; --i)
		{
			LocalBackpackItem* previous = static_cast<LocalBackpackItem*>(getChild(i - 1));
			LocalBackpackItem* current = static_cast<LocalBackpackItem*>(getChild(i));
			current->setItem(previous->getItem());
		}
		static_cast<LocalBackpackItem*>(getChild(insertAt))->setItem(item);
		lastRemovedIndex = -1;
	}

	// Hooks up the local player, backpack or item when a child is added.
	void LocalBackpack::onEvent(const Instance* source, ChildAdded event)
	{
		if (Network::Player* player = dynamic_cast<Network::Player*>(event.child.get()))
		{
			if (player == Network::Players::findLocalPlayer(this))
				onLocalPlayerAdded(player);
		}
		else if (Backpack* backpack = dynamic_cast<Backpack*>(event.child.get()))
		{
			onLocalBackpackAdded(backpack);
		}
		else if (BackpackItem* item = dynamic_cast<BackpackItem*>(event.child.get()))
		{
			insertBackpackItem(item);
		}
	}

	// Unhooks the player or backpack, or removes the item's slot.
	void LocalBackpack::onEvent(const Instance* source, ChildRemoved event)
	{
		if (Network::Player* player = dynamic_cast<Network::Player*>(event.child.get()))
		{
			if (player == localPlayer.get())
				clearLocalPlayer();
		}
		else if (dynamic_cast<Backpack*>(event.child.get()))
		{
			clearLocalBackpack();
		}
		else if (BackpackItem* item = dynamic_cast<BackpackItem*>(event.child.get()))
		{
			removeBackpackItem(item);
		}
	}

	void LocalBackpack::onEvent(const Instance* source, DescendantAdded event)
	{
		if (BackpackItem* item = dynamic_cast<BackpackItem*>(event.instance.get()))
			insertBackpackItem(item);
	}

	void LocalBackpack::onEvent(const Instance* source, DescendantRemoving event)
	{
		if (BackpackItem* item = dynamic_cast<BackpackItem*>(event.instance.get()))
			removeBackpackItem(item);
	}

	void LocalBackpack::onEvent(const Network::Player* source, Network::CharacterAdded event)
	{
		onLocalCharacterAdded(event.character.get());
	}

	void LocalBackpack::onEvent(const Network::Player* source, Network::CharacterRemoving event)
	{
		if (localCharacter)
			clearLocalCharacter();
	}
}
