// 2008-06 native RBX::HopperBin selection bodies (inactive), split from the original Hopper unit 005cf160..005d1770
// (native-classes/Hopper.cpp holds the rest; classes and layout in native-headers/v8datamodel/Hopper.h, read-only).
// Bodies after the donor tools/rbxgs v8datamodel/Hopper.cpp; identities from work/2008-06/identity-registry.json and
// the only caller HopperBin::onLocalClicked 005d1340.
//   onSelectScript  005d1240: ServiceProvider::find<Workspace> 00491e50, new ScriptMouseCommand (0x24 bytes, ctor
//                   006430e0), Workspace::setMouseCommand 005a1fc0, ScriptMouseCommand::getMouse 005cf8d0 (out of
//                   line in this unit), desc_Selected (00979d18) SignalDescImpl<1,...>::fire 0049d200 with this+0x14
//                   (the SignalSource base).
//   onSelectCommand 005d0ec0: inline first step of Instance::getRootAncestor (parent +0x104) then the out-of-line
//                   0042a5f0; EnumDesc<BinType>::singleton (call_once 00557330 / 005d0300), convertToString 00448360,
//                   + "Tool" (008390e0), DataModel VerbContainer (+0x1c8) getVerb(std::string) 00583380, Verb slot 2
//                   isEnabled, Verb slot 4 doIt(&workspace->getDataState()) (Workspace +0x3a8).
//   drawSelected    005d1670 (`return active;`) is already the inline body in Hopper.h; not duplicated here.
// Proof (2026-11-13): onSelectScript 005d1240 is byte-identical (244 bytes, relocations masked; every call target and
// the desc_Selected data reference agree) to the candidate object, but prove.py lists it as a draft without candidates
// because the function table has no start at 005d1240 (005d11e0 setTextureId is recorded as 340 bytes and swallows it).
// getMouse 005cf8d0 is prove.py inactive_exact. onSelectCommand (2026-11-20): the core headers now carry the inline
// Instance::getRootAncestor and the call_once EnumDesc::singleton, so the former NATIVE_HOPPERBINSELECT_PENDING guard is
// gone; prove.py inactive_exact for 005d0ec0 (244 bytes), doSingleton 005d0300 and callDoSingleton 005d0360.
#include "v8datamodel/Hopper.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/ScriptMouseCommand.h"
#include "v8datamodel/Mouse.h"
#include "v8datamodel/DataModel.h"
#include "v8tree/Verb.h"

namespace RBX
{
	// Defined with external linkage in native-classes/Hopper.cpp (00979d18); the original is one Hopper unit, split
	// here, so this declaration only names the Hopper.cpp object (no Hopper.h declaration exists).
	extern Reflection::SignalDesc<HopperBin, void(boost::shared_ptr<Instance>)> desc_Selected;
	// Defined with external linkage in native-classes/Hopper.cpp (00979cbc, dynamic initializer 007f5df0;
	// setTextureId passes it to raisePropertyChanged).
	extern Reflection::PropDescriptor<BackpackItem, TextureId> desc_TextureId;

	// 005cfcd0 (vtable slot render2d; donor tools/rbxgs v8datamodel/Hopper.cpp body). TopMenuBar::render2d 00574050,
	// findFirstChildOfType<BackpackItem> 005cfc30 (out of line in this unit), Adorn slot 4 getViewport, GuiRoot::
	// normalizedFontSize(12) 00573770, Color3::white 00514a60 widened to Color4 (alpha fld1), Color4::zero 007baf10
	// (Color4::clear() is ICF-identical to it), literal 0083ad60, Adorn slot 13 drawFont2D(XALIGN_LEFT 1,
	// YALIGN_BOTTOM 3, PROPORTIONAL_SPACING 0).
	// NEAR MISS (249/251 bytes): the only difference is the drawFont2D vtable load. The target computes the slot
	// address early (`mov edi, [esi]; add edi, 0x34` before the Color4::zero call, then `mov edx, [edi]`); this unit
	// emits `mov edx, [edi + 0x34]` (and the `je` target moves by 2). Rejected variants: (1) G3D::Color4::clear()
	// (donor) and (2) G3D::Color4::zero() (registry name of 007baf10): identical output. Kept zero(). (3) 2026-11-14:
	// a named `G3D::Color4 color(G3D::Color3::white())` local (as in HealthHud / BackpackItemRender): identical
	// output. Parked after three rejected variants.
	void StarterPackService::render2d(Adorn* adorn)
	{
		TopMenuBar::render2d(adorn);

		if (findFirstChildOfType<BackpackItem>())
		{
			G3D::Rect2D viewPort = adorn->getViewport();
			int fontSize = GuiRoot::normalizedFontSize(12);
			G3D::Vector2 pos2d = viewPort.x0y1() + G3D::Vector2(4.0f, -4.0f);

			adorn->drawFont2D(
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

	// 005d11e0 (setter of desc_TextureId). ContentId operator!= 0055bd60 (value first), std::string::operator= then the
	// Name* copy (+0x19c), ServiceProvider::find<Workspace> 00491e50, Workspace::raiseDrawChanged inline
	// (Notifier<Workspace, DrawChanged>::raise 00576940 on Workspace +0x344), raisePropertyChanged 0040db00. The 2008
	// body has no ContentProvider::requestContentFile call (the donor's later addition).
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

	// 005d1240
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

	// 005d0ec0. Uses the donor's inline `Instance* getRootAncestor() { return parent ? parent->getRootAncestor()
	// : this; }` (now in core v8tree/Instance.h); MSVC inlines the first step (parent +0x104) and calls the
	// out-of-line copy 0042a5f0 (?getRootAncestor@Instance@RBX@@QAEPAV12@XZ, which only recurses on itself). The
	// RBXASSERTs of the donor are compiled out in this build (no assert code in 005d0ec0).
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

	// 005d13d0 (setter of desc_legacyTextureName "TextureName", Hopper.cpp; also called by setBinType 005d16d0):
	// "Textures\\" (0083b4c0) + value + ".png" (0083b4b8) through the two MSVCP90 operator+ imports, ContentId::fromAssets
	// 0055c500 (std::string overload), the TextureId(const ContentId&) copy (string copy + mimeTypePtr +0x1c), then
	// BackpackItem::setTextureId 005d11e0.
	void HopperBin::setLegacyTextureName(const std::string& value)
	{
		// Rejected: setTextureId(ContentId::fromAssets(...)) as one expression keeps the temporaries alive across the
		// call (250 B); the target destroys them first, so the TextureId is a named local.
		TextureId textureId = ContentId::fromAssets("Textures\\" + value + ".png");
		setTextureId(textureId);
	}

	// 005d1770 (registry placeholder func_005d1770; setter of desc_legacyCommand "Command", Hopper.cpp, stored by its
	// dynamic initializer 007f5ec0): EnumDesc<BinType>::singleton (call_once 00557330 / 005d0300), Name::lookup 00554290,
	// convertToValue(const Name&) (COMDAT 005ed300), then setBinType 005d16d0 with SCRIPT_BIN (0) on failure.
	// Statement shape: tools/openrbx and tools/rbxgs Hopper.cpp.
	// INFERRED: the target takes text.c_str() before EnumDesc::singleton() and calls Name::lookup(const char*) after it,
	// the shape of an inline EnumDesc::convertToValue(const char*, Enum&) { return convertToValue(Name::lookup(text),
	// value); } called as convertToValue(text.c_str(), v) (batch 30 core proposal for reflection/enumconverter.h). The
	// core header has only the std::string overload, so this file-local helper copies that inline.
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
}

// 2008-06 native RBX::Hopper / StarterPackService / LegacyHopperService / BackpackItem / HopperBin (inactive): the
// original Hopper unit 005cf160..005d1770 (dynamic initializers 007f5df0..007f5ef0, atexit functions 007feed0..
// 007fefb0). Evidence in native-headers/v8datamodel/Hopper.h.
#include "v8datamodel/Backpack.h"

namespace RBX
{
	const char sBackpackItem[] = "BackpackItem";        // 0083a730 (doDeclare / classDescriptor)
	const char sHopperBin[] = "HopperBin";              // 0083a740
	// dup5: char const * const RBX::sStarterPackService defined in native-classes/NameConstants2008B.cpp (obj NameConstants2008B.obj); definition dropped here   // 0083a74c (also the constructor's setName)
	// dup5: char const * const RBX::sLegacyHopperService defined in native-classes/NameConstants2008B.cpp (obj NameConstants2008B.obj); definition dropped here       // 0083a758 (also the constructor's setName)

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

	// Dynamic initializers 007f5df0, 007f5e30, 007f5e70, 007f5e90, 007f5ec0, 007f5ef0 (in this order).
	// desc_TextureId (00979cbc) and desc_Selected (00979d18) have external linkage so the split unit
	// HopperBinSelect.cpp (setTextureId 005d11e0, onSelectScript 005d1240) can reference them.
	// dup5: class RBX::Reflection::PropDescriptor<class RBX::BackpackItem,class RBX::TextureId> RBX::desc_Textur defined in native-classes/Hopper.cpp (obj Hopper.obj); definition dropped here
	// dup5: class RBX::Reflection::EnumPropDescriptor<class RBX::HopperBin,enum RBX::HopperBin::BinType> RBX::de defined in native-classes/Hopper.cpp (obj Hopper.obj); definition dropped here
	Reflection::SignalDesc<HopperBin, void(boost::shared_ptr<Instance>)> desc_Selected("Selected", "mouse");
	static Reflection::SignalDesc<HopperBin, void(void)> desc_Deselected("Deselected");
	static Reflection::PropDescriptor<HopperBin, std::string> desc_legacyCommand("Command", "Data", NULL, &HopperBin::setLegacyCommand, Reflection::PropertyDescriptor::LEGACY);
	static Reflection::PropDescriptor<HopperBin, std::string> desc_legacyTextureName("TextureName", "Data", NULL, &HopperBin::setLegacyTextureName, Reflection::PropertyDescriptor::LEGACY);

	// 005d0140 (placeholder func_005d0140, 444 B): EnumDescriptor ctor 0056c590 ("BinType" 0083aef4, typeid 0095203c),
	// then addPair 0064d530 for 0..7 with "Script" 00816d90, "GameTool" 0083aee8, "Grab" 0083aee0, "Clone" 0082d96c,
	// "Hammer" 0083aed8, "Slingshot" 0083aecc, "Rocket" 0083aec4, "Laser" 0083aebc (openrbx Hopper.cpp, same order).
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

	// dup5: public: class RBX::TextureId const __thiscall RBX::BackpackItem::getTextureId(void)const  defined in native-classes/Hopper.cpp (obj Hopper.obj); definition dropped here

	// dup5: protected: virtual class G3D::Vector2 __thiscall RBX::BackpackItem::getSize(void)const  defined in native-classes/Hopper.cpp (obj Hopper.obj); definition dropped here

	// dup5: protected: virtual bool __thiscall RBX::Hopper::askAddChild(class RBX::Instance const *)const  defined in native-classes/Hopper.cpp (obj Hopper.obj); definition dropped here

	// dup5: protected: virtual bool __thiscall RBX::Hopper::askSetParent(class RBX::Instance const *)const  defined in native-classes/Hopper.cpp (obj Hopper.obj); definition dropped here

	// dup5: private: virtual bool __thiscall RBX::BackpackItem::askSetParent(class RBX::Instance const *)const  defined in native-classes/Hopper.cpp (obj Hopper.obj); definition dropped here

	// dup5: private: virtual bool __thiscall RBX::BackpackItem::askAddChild(class RBX::Instance const *)const  defined in native-classes/Hopper.cpp (obj Hopper.obj); definition dropped here

	// dup5: public: __thiscall RBX::Hopper::Hopper(void) defined in native-classes/Hopper.cpp (obj Hopper.obj); definition dropped here

	// dup5: protected: virtual bool __thiscall RBX::BackpackItem::isEnabled(void) defined in native-classes/Hopper.cpp (obj Hopper.obj); definition dropped here

	// dup5: public: virtual __thiscall RBX::LegacyHopperService::~LegacyHopperService(void) defined in native-classes/Hopper.cpp (obj Hopper.obj); definition dropped here

	// dup5: private: virtual void __thiscall RBX::LegacyHopperService::onServiceProvider(class RBX::ServiceProvi defined in native-classes/Hopper.cpp (obj Hopper.obj); definition dropped here

	// dup5: public: __thiscall RBX::StarterPackService::StarterPackService(void) defined in native-classes/Hopper.cpp (obj Hopper.obj); definition dropped here

	// dup5: public: __thiscall RBX::LegacyHopperService::LegacyHopperService(void) defined in native-classes/Hopper.cpp (obj Hopper.obj); definition dropped here

	// dup5: public: virtual void __thiscall RBX::HopperBin::onLocalClicked(void) defined in native-classes/Hopper.cpp (obj Hopper.obj); definition dropped here

	// dup5: public: virtual void __thiscall RBX::HopperBin::onLocalOtherClicked(void) defined in native-classes/Hopper.cpp (obj Hopper.obj); definition dropped here

	// dup5: public: __thiscall RBX::HopperBin::HopperBin(void) defined in native-classes/Hopper.cpp (obj Hopper.obj); definition dropped here
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class RBX::Reflection::EnumDesc<enum RBX::HopperBin::BinType>;
template class RBX::Reflection::SignalDescImpl<0,void __cdecl(void)>;
template class RBX::Reflection::TypedPropertyDescriptor<enum RBX::HopperBin::BinType>;
template class std::_Container_base_aux_alloc_real<std::allocator<enum RBX::HopperBin::BinType> >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::Name const * const,enum RBX::HopperBin::BinType> > >;
template class std::_Tmap_traits<RBX::Name const *,enum RBX::HopperBin::BinType,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::HopperBin::BinType> >,0>;
template class std::_Tree<std::_Tmap_traits<RBX::Name const *,enum RBX::HopperBin::BinType,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::HopperBin::BinType> >,0> >;
template class std::_Vector_val<enum RBX::HopperBin::BinType,std::allocator<enum RBX::HopperBin::BinType> >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Name const *,enum RBX::HopperBin::BinType,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::HopperBin::BinType> >,0> >::_Node *>;
template class std::map<RBX::Name const *,enum RBX::HopperBin::BinType,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::HopperBin::BinType> > >;
template class std::vector<enum RBX::HopperBin::BinType,std::allocator<enum RBX::HopperBin::BinType> >;

// Name registrations emitted by this unit (bytes and sX relocation identity proven against the 2008-06 client).
// dup5: char const * const RBX::sHopperBin defined in native-classes/NameConstants2008B.cpp (obj NameConstants2008B.obj); definition dropped here
// dup5: char const * const RBX::sBackpackItem defined in native-classes/NameConstants2008B.cpp (obj NameConstants2008B.obj); definition dropped here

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
