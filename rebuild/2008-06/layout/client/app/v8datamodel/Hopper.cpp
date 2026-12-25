// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Workspace.h"
#include "v8datamodel/ScriptMouseCommand.h"
#include "v8datamodel/Mouse.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Backpack.h"
#include "reflection/reflection.inl"
#include "v8datamodel/PartInstance.h"
#include "Network/Players.h"
#include "StandardVerbs.h"
#include "Network/Client2008.h"
#include "Network/Server2008.h"
#include "v8datamodel/Hopper.h"
#include "LocalBackpack2008/LocalBackpack2008.h"

namespace RBX
{
	extern Reflection::SignalDesc<HopperBin, void(boost::shared_ptr<Instance>)> desc_Selected;
	extern Reflection::PropDescriptor<BackpackItem, TextureId> desc_TextureId;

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

	void HopperBin::setLegacyTextureName(const std::string& value)
	{
		// Rejected: setTextureId(ContentId::fromAssets(...)) as one expression keeps the temporaries alive across the
		// call (250 B); the target destroys them first, so the TextureId is a named local.
		TextureId textureId = ContentId::fromAssets("Textures\\" + value + ".png");
		setTextureId(textureId);
	}

	// INFERRED: the target takes text.c_str() before EnumDesc::singleton() and calls Name::lookup(const char*) after it,
	template<class Enum>
	static inline bool convertEnumText(const Reflection::EnumDesc<Enum>& desc, const char* text, Enum& value)
	{
		return desc.convertToValue(Name::lookup(text), value);
	}

	void HopperBin::setLegacyCommand(const std::string& text)
	{
		BinType newBinType;

		if (!convertEnumText(Reflection::EnumDesc<BinType>::singleton(), text.c_str(), newBinType))
		{
			newBinType = SCRIPT_BIN;
		}

		setBinType(newBinType);
	}

	extern const char sBackpackItem[];        // 0083a730 (doDeclare / classDescriptor)
	extern const char sStarterPackService[];  // 0083a74c (also the constructor's setName)
	extern const char sLegacyHopperService[]; // 0083a758 (also the constructor's setName)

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

	void BackpackItem::render2d(Adorn* adorn) // 005d05d0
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
}

// INFERRED: 0x802890 is the import slot for MSVCR90!_invalid_parameter_noinfo,
// modelled as a function pointer variable, as in the byte-exact analog.
extern "C" void(__cdecl* g_00802890)();

// INFERRED: the two type descriptors passed to ___RTDynamicCast (source and target types).
extern "C" char g_0092907c;
extern "C" char g_00951950;

// ___RTDynamicCast
extern "C" void* __cdecl fn_006a17c6(void*, long, const void*, const void*, int);

struct Container;

struct Proxy
{
	Container* container;
};

struct Container
{
	Proxy* proxy;
	unsigned char padding[8];
	unsigned char* first;
	unsigned char* last;
};

struct Service
{
	unsigned char padding[0x108];
	Container* items;
};

extern "C" void* __fastcall fn_005cfc30(Service* self, int unusedEdx)
{
	Container* c = self->items;
	if (c)
	{
		unsigned char* finish = c->last;
		void(__cdecl * report)() = g_00802890;

		if (c->first > finish)
			report();
		Proxy* finishOwner = c->proxy;

		c = self->items;
		unsigned char* current = c->first;
		if (current > c->last)
			report();
		Proxy* owner = c->proxy;

		for (;;)
		{
			if (!owner || owner != finishOwner)
				report();

			if (current == finish)
				break;

			if (!owner)
				report();
			Container* range = owner ? owner->container : 0;
			if (current >= range->last)
				report();

			void* result = fn_006a17c6(*reinterpret_cast<void**>(current), 0, &g_0092907c, &g_00951950, 0);
			if (result)
				return result;

			if (!owner)
				report();
			range = owner ? owner->container : 0;
			if (current >= range->last)
				report();

			current += 8;
		}
	}
	return 0;
}

template class RBX::Reflection::EnumDesc<enum RBX::HopperBin::BinType>;
template class RBX::Reflection::SignalDescImpl<0, void(void)>;
template class RBX::Reflection::TypedPropertyDescriptor<enum RBX::HopperBin::BinType>;
template class std::_Container_base_aux_alloc_real<std::allocator<enum RBX::HopperBin::BinType> >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::Name const* const, enum RBX::HopperBin::BinType> > >;
template class std::_Tmap_traits<RBX::Name const*, enum RBX::HopperBin::BinType, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, enum RBX::HopperBin::BinType> >, 0>;
template class std::_Tree<std::_Tmap_traits<RBX::Name const*, enum RBX::HopperBin::BinType, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, enum RBX::HopperBin::BinType> >, 0> >;
template class std::_Vector_val<enum RBX::HopperBin::BinType, std::allocator<enum RBX::HopperBin::BinType> >;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::Name const*, enum RBX::HopperBin::BinType, std::less<RBX::Name const*>,
        std::allocator<std::pair<RBX::Name const* const, enum RBX::HopperBin::BinType> >, 0> >::_Node*>;
template class std::map<RBX::Name const*, enum RBX::HopperBin::BinType, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, enum RBX::HopperBin::BinType> > >;
template class std::vector<enum RBX::HopperBin::BinType, std::allocator<enum RBX::HopperBin::BinType> >;
template void RBX::Name::callDoDeclare<RBX::sHopperBin>();
template void RBX::Name::callDoDeclare<RBX::sBackpackItem>();

extern "C" char g_0083ba4c[]; // INFERRED: unnamed global at 0x0083ba4c in the original
extern "C" char g_0083ba68[]; // INFERRED: unnamed global at 0x0083ba68 in the original
extern "C" char g_0083ba70[]; // INFERRED: unnamed global at 0x0083ba70 in the original
extern "C" char g_0083ba7c[]; // INFERRED: unnamed global at 0x0083ba7c in the original
extern "C" char g_0083ba94[]; // INFERRED: unnamed global at 0x0083ba94 in the original
extern "C" char g_0083baa0[]; // INFERRED: unnamed global at 0x0083baa0 in the original
extern "C" char g_0083bab0[]; // INFERRED: unnamed global at 0x0083bab0 in the original
extern "C" char g_0083babc[]; // INFERRED: unnamed global at 0x0083babc in the original
extern "C" char g_0083bacc[]; // INFERRED: unnamed global at 0x0083bacc in the original
extern "C" char g_0083badc[]; // INFERRED: unnamed global at 0x0083badc in the original
extern "C" char g_0083baec[]; // INFERRED: unnamed global at 0x0083baec in the original
extern "C" char g_0083bafc[]; // INFERRED: unnamed global at 0x0083bafc in the original
extern "C" char g_0083bb0c[]; // INFERRED: unnamed global at 0x0083bb0c in the original
extern "C" char g_0083bb1c[]; // INFERRED: unnamed global at 0x0083bb1c in the original
extern "C" char g_0083bb24[]; // INFERRED: unnamed global at 0x0083bb24 in the original
extern "C" char g_0083bb2c[]; // INFERRED: unnamed global at 0x0083bb2c in the original
extern "C" char g_0083bb3c[]; // INFERRED: unnamed global at 0x0083bb3c in the original
// INFERRED: class type unknown; target is a destructor-like body that resets vtables then tail-jumps to a shared cleanup.

extern "C" void __fastcall fn_005d1bb0(void* self, int unusedEdx)
{
	char* p = (char*)self;
	int* table = *(int**)(p + 0x134);

	*(int*)(p + 0x000) = ((int)&g_0083bb3c);
	*(int*)(p + 0x010) = ((int)&g_0083bb2c);
	*(int*)(p + 0x014) = ((int)&g_0083bb24);
	*(int*)(p + 0x020) = ((int)&g_0083bb1c);
	*(int*)(p + 0x024) = ((int)&g_0083bb0c);
	*(int*)(p + 0x044) = ((int)&g_0083bafc);
	*(int*)(p + 0x064) = ((int)&g_0083baec);
	*(int*)(p + 0x084) = ((int)&g_0083badc);
	*(int*)(p + 0x0a4) = ((int)&g_0083bacc);
	*(int*)(p + 0x0c4) = ((int)&g_0083babc);
	*(int*)(p + 0x130) = ((int)&g_0083bab0);
	*(int*)(p + 0x1a0) = ((int)&g_0083baa0);
	*(int*)(p + 0x1c0) = ((int)&g_0083ba94);
	*(int*)(p + 0x1cc) = ((int)&g_0083ba7c);

	*(int*)(p + table[1] + 0x134) = ((int)&g_0083ba70);
	table = *(int**)(p + 0x134);
	*(int*)(p + table[2] + 0x134) = ((int)&g_0083ba68);
	table = *(int**)(p + 0x134);
	*(int*)(p + table[3] + 0x134) = ((int)&g_0083ba4c);

	table = *(int**)(p + 0x134);
	int offset = table[1];
	*(int*)(p + offset + 0x130) = offset - 0x2b8;
	table = *(int**)(p + 0x134);
	offset = table[2];
	*(int*)(p + offset + 0x130) = offset - 0x2c0;
	table = *(int**)(p + 0x134);
	offset = table[3];
	*(int*)(p + offset + 0x130) = offset - 0x2c8;

	((RBX::PartInstance*)self)->RBX::PartInstance::~PartInstance();
}

namespace RBX
{
	const char sBackpack[] = "Backpack"; // 0083b738 (doDeclare 00489e1b, classDescriptor 005c0189)

	// Names the Hopper.cpp descriptor object (00979cf4, dynamic initializer 007f5e30). INFERRED: external linkage; in
	// Hopper.cpp it is still `static` (proposal to its owner), so this declaration only fixes the relocation identity.
	extern Reflection::EnumPropDescriptor<HopperBin, HopperBin::BinType> desc_BinType;

	// 005d16d0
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

	// 005d18e0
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
}

template class boost::shared_ptr<RBX::GuiItem>;

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Backpack, RBX::Hopper,
    RBX::sBackpack>::Creator::create() const;

namespace RBX
{

	static __declspec(noinline) void checkRunPermissions(Instance* instance)
	{
		if (Network::Client::clientIsPresent(instance, true) && !Network::Server::serverIsPresent(instance, true))
		{
			std::string message("Insufficinet permissions");
			throw std::runtime_error(message);
		}
	}

	bool ClearBackpack::isEnabled() const
	{
		Network::Player* player = Network::Players::findLocalPlayer(dataModel);
		if (player)
		{
			Backpack* backpack = player->getPlayerBackpack();
			if (backpack)
				return backpack->numChildren() > 0;
		}
		return false;
	}

	void ClearBackpack::doIt(IDataState*)
	{
		checkRunPermissions(dataModel);
		if (Network::Player* player = Network::Players::findLocalPlayer(dataModel))
			player->getPlayerBackpack()->removeAllChildren();
	}

	ClearBackpack::ClearBackpack(DataModel* dm)
	    : Verb(dm ? static_cast<VerbContainer*>(dm) : 0, std::string("ClearBackpack")),
	      dataModel(dm)
	{
	}
}

namespace RBX
{

	bool ClearStarterpack::isEnabled() const
	{
		if (dataModel)
		{
			StarterPackService* starter =
			    ServiceProvider::find<StarterPackService>(static_cast<const ServiceProvider*>(dataModel));
			if (starter)
				return starter->numChildren() > 0;
		}
		return false;
	}

	void ClearStarterpack::doIt(IDataState*)
	{
		checkRunPermissions(dataModel);
		StarterPackService* starter =
		    ServiceProvider::find<StarterPackService>(static_cast<const ServiceProvider*>(dataModel));
		if (starter)
			starter->removeAllChildren();
	}

	ClearStarterpack::ClearStarterpack(RBX::DataModel* dm) : Verb(dm, std::string("ClearStarterpack")), dataModel(dm) {}
}

namespace RBX
{
	LocalBackpack::LocalBackpack() : lastRemovedIndex(-1)
	{
		yLocation = Rect::BOTTOM;
	}

	const char sLocalBackpackItem[] = "LocalBackpackItem";
	const char sLocalBackpack[] = "LocalBackpack";

	template<class Class>
	Class* ServiceProvider::create(const Instance* context)
	{
		while (context)
		{
			if (const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(context))
				return provider->create<Class>();
			context = context->getParent();
		}
		return NULL;
	}

	int GuiRoot::normalizedFontSize(int fontSize)
	{
		static G3D::Vector2 percentSize(100.0f, 75.0f);
		return G3D::iRound(floorf(fontSize * toPixelSize(percentSize).x * 0.001f));
	}

	// ---- LocalBackpackItem ---------------------------------------------------------------------------------------
	LocalBackpackItem::LocalBackpackItem() {}

	G3D::Vector2 LocalBackpackItem::getSize() const
	{
		float width = GuiRoot::toPixelSize(G3D::Vector2(10.0f, 10.0f)).x;
		return G3D::Vector2(width, width);
	}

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

	bool LocalBackpack::onKey(int key)
	{
		if (key <= numChildren())
		{
			onClick(static_cast<LocalBackpackItem*>(getChild(key - 1)));
			return true;
		}
		return false;
	}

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

	void LocalBackpack::clearLocalCharacter()
	{
		if (localCharacter)
		{
			Notifier<Instance, DescendantAdded>::disconnect(localCharacter, this);
			Notifier<Instance, DescendantRemoving>::disconnect(localCharacter, this);
			localCharacter.reset();
		}
	}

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

	void LocalBackpack::onLocalCharacterAdded(Instance* added)
	{
		localCharacter = shared_from(added);
		Notifier<Instance, DescendantAdded>::connect(localCharacter, this);
		Notifier<Instance, DescendantRemoving>::connect(localCharacter, this);
	}

	void LocalBackpack::onLocalPlayerAdded(Network::Player* added)
	{
		localPlayer = shared_from(added);
		Notifier<Instance, ChildAdded>::connect(localPlayer, this);
		Notifier<Instance, ChildRemoved>::connect(localPlayer, this);
		Notifier<Network::Player, Network::CharacterAdded>::connect(localPlayer, this);
		Notifier<Network::Player, Network::CharacterRemoving>::connect(localPlayer, this);
	}

	void LocalBackpack::onLocalBackpackAdded(Backpack* added)
	{
		localBackpack = shared_from(added);
		Notifier<Instance, ChildAdded>::connect(localBackpack, this);
		Notifier<Instance, ChildRemoved>::connect(localBackpack, this);
	}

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

template class std::_Vector_const_iterator<RBX::Listener<RBX::Instance, RBX::DescendantAdded>*,
    std::allocator<RBX::Listener<RBX::Instance, RBX::DescendantAdded>*> >;
template class std::_Vector_const_iterator<RBX::Listener<RBX::Instance, RBX::DescendantRemoving>*,
    std::allocator<RBX::Listener<RBX::Instance, RBX::DescendantRemoving>*> >;
template class std::_Vector_const_iterator<RBX::Listener<RBX::Network::Player, RBX::Network::CharacterAdded>*,
    std::allocator<RBX::Listener<RBX::Network::Player, RBX::Network::CharacterAdded>*> >;
template class std::_Vector_const_iterator<RBX::Listener<RBX::Network::Player, RBX::Network::CharacterRemoving>*,
    std::allocator<RBX::Listener<RBX::Network::Player, RBX::Network::CharacterRemoving>*> >;
template class std::_Vector_iterator<RBX::Listener<RBX::Instance, RBX::DescendantAdded>*,
    std::allocator<RBX::Listener<RBX::Instance, RBX::DescendantAdded>*> >;
template class std::_Vector_iterator<RBX::Listener<RBX::Instance, RBX::DescendantRemoving>*,
    std::allocator<RBX::Listener<RBX::Instance, RBX::DescendantRemoving>*> >;
template class std::_Vector_iterator<RBX::Listener<RBX::Network::Player, RBX::Network::CharacterAdded>*,
    std::allocator<RBX::Listener<RBX::Network::Player, RBX::Network::CharacterAdded>*> >;
template class std::_Vector_iterator<RBX::Listener<RBX::Network::Player, RBX::Network::CharacterRemoving>*,
    std::allocator<RBX::Listener<RBX::Network::Player, RBX::Network::CharacterRemoving>*> >;
template class std::vector<RBX::Listener<RBX::Network::Player, RBX::Network::CharacterAdded>*,
    std::allocator<RBX::Listener<RBX::Network::Player, RBX::Network::CharacterAdded>*> >;
template class std::vector<RBX::Listener<RBX::Network::Player, RBX::Network::CharacterRemoving>*,
    std::allocator<RBX::Listener<RBX::Network::Player, RBX::Network::CharacterRemoving>*> >;

template class RBX::Listener<RBX::Instance, RBX::DescendantAdded>;
template class RBX::Listener<RBX::Instance, RBX::DescendantRemoving>;
template class RBX::Listener<RBX::Network::Player, RBX::Network::CharacterAdded>;
template class RBX::Listener<RBX::Network::Player, RBX::Network::CharacterRemoving>;
template class boost::shared_ptr<RBX::LocalBackpackItem>;
