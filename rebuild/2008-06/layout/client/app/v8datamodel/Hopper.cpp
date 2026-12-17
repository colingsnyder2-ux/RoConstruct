// =============================================================================
// Hopper.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Hopper.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "v8datamodel/Hopper.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/ScriptMouseCommand.h"
#include "v8datamodel/Mouse.h"
#include "v8datamodel/DataModel.h"
#include "v8tree/Verb.h"
#include "v8datamodel/Backpack.h"
#include "util/Name.h"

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

			a->drawFont2D(
				"StarterPack - these items will be given to each new player",
				pos2d,
				fontSize,
				G3D::Color3::white(),
				G3D::Color4::zero(),
				Adorn::XALIGN_LEFT,
				Adorn::YALIGN_BOTTOM,
				Adorn::PROPORTIONAL_SPACING
			);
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
	extern const char sStarterPackService[];   // 0083a74c (also the constructor's setName)
	extern const char sLegacyHopperService[];       // 0083a758 (also the constructor's setName)

	// Template members the shared headers only declare (same definitions as Team.cpp / Flag.cpp).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template<class D, const char* N>
	const Name& NonFactoryProduct<D, N>::className() { return Name::declare<N>(); }

	template<class D, const char* N>
	const Name& NonFactoryProduct<D, N>::getClassName() const { return className(); }

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}

	Reflection::PropDescriptor<BackpackItem, TextureId> desc_TextureId(
		"TextureId",
		"Data",
		&BackpackItem::getTextureId,
		&BackpackItem::setTextureId,
		Reflection::PropertyDescriptor::STANDARD);
	Reflection::EnumPropDescriptor<HopperBin, HopperBin::BinType> desc_BinType(
		"BinType",
		"Data",
		&HopperBin::getBinType,
		&HopperBin::setBinType,
		Reflection::PropertyDescriptor::STANDARD);
	Reflection::SignalDesc<HopperBin, void(boost::shared_ptr<Instance>)> desc_Selected("Selected", "mouse");
	static Reflection::SignalDesc<HopperBin, void(void)> desc_Deselected("Deselected");
	static Reflection::PropDescriptor<HopperBin, std::string> desc_legacyCommand(
		"Command",
		"Data",
		NULL,
		&HopperBin::setLegacyCommand,
		Reflection::PropertyDescriptor::LEGACY);
	static Reflection::PropDescriptor<HopperBin, std::string> desc_legacyTextureName(
		"TextureName",
		"Data",
		NULL,
		&HopperBin::setLegacyTextureName,
		Reflection::PropertyDescriptor::LEGACY);

	Reflection::EnumDesc<HopperBin::BinType>::EnumDesc()
		: EnumDescriptor("BinType", typeid(HopperBin::BinType))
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

	LegacyHopperService::~LegacyHopperService()
	{
	}

	void LegacyHopperService::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (newProvider)
		{
			StarterPackService* starterPack = ServiceProvider::create<StarterPackService>(newProvider);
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

	HopperBin::HopperBin()
		: binType(SCRIPT_BIN),
		active(false)
	{
		setName("HopperBin");
	}
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class RBX::Reflection::EnumDesc<enum RBX::HopperBin::BinType>;
template class RBX::Reflection::SignalDescImpl<0,void(void)>;
template class RBX::Reflection::TypedPropertyDescriptor<enum RBX::HopperBin::BinType>;
template class std::_Container_base_aux_alloc_real<std::allocator<enum RBX::HopperBin::BinType> >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::Name const * const,enum RBX::HopperBin::BinType> > >;
template class std::_Tmap_traits<RBX::Name const *,enum RBX::HopperBin::BinType,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::HopperBin::BinType> >,0>;
template class std::_Tree<std::_Tmap_traits<RBX::Name const *,enum RBX::HopperBin::BinType,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::HopperBin::BinType> >,0> >;
template class std::_Vector_val<enum RBX::HopperBin::BinType,std::allocator<enum RBX::HopperBin::BinType> >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Name const *,enum RBX::HopperBin::BinType,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::HopperBin::BinType> >,0> >::_Node *>;
template class std::map<RBX::Name const *,enum RBX::HopperBin::BinType,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::HopperBin::BinType> > >;
template class std::vector<enum RBX::HopperBin::BinType,std::allocator<enum RBX::HopperBin::BinType> >;

template void RBX::Name::callDoDeclare<RBX::sHopperBin>();
template void RBX::Name::callDoDeclare<RBX::sBackpackItem>();

// INFERRED: 0x802890 is the import slot for MSVCR90!_invalid_parameter_noinfo,
// modelled as a function pointer variable, as in the byte-exact analog.
extern "C" void (__cdecl *g_00802890)();

// INFERRED: the two type descriptors passed to ___RTDynamicCast (source and target types).
extern "C" char g_0092907c;
extern "C" char g_00951950;

// ___RTDynamicCast
extern "C" void* __cdecl fn_006a17c6(void*, long, const void*, const void*, int);

struct Container;

struct Proxy {
	Container* container;
};

struct Container {
	Proxy* proxy;
	unsigned char padding[8];
	unsigned char* first;
	unsigned char* last;
};

struct Service {
	unsigned char padding[0x108];
	Container* items;
};

extern "C" void* __fastcall fn_005cfc30(Service* self, int unusedEdx)
{
	Container* c = self->items;
	if (c) {
		unsigned char* finish = c->last;
		void (__cdecl *report)() = g_00802890;

		if (c->first > finish)
			report();
		Proxy* finishOwner = c->proxy;

		c = self->items;
		unsigned char* current = c->first;
		if (current > c->last)
			report();
		Proxy* owner = c->proxy;

		for (;;) {
			if (!owner || owner != finishOwner)
				report();

			if (current == finish)
				break;

			if (!owner)
				report();
			Container* range = owner ? owner->container : 0;
			if (current >= range->last)
				report();

			void* result = fn_006a17c6(
				*reinterpret_cast<void**>(current), 0,
			&g_0092907c,
				&g_00951950, 0);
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

// INFERRED: sub_0048e810 (placeholder name for 0048e810 from the identity tier; body byte-proved against the native headers by the placeholder lane)

namespace RBX
{

	boost::shared_ptr<Object> __stdcall sub_0048e810()
	{
		return Creatable<Instance>::create<HopperBin>();
	}

}
