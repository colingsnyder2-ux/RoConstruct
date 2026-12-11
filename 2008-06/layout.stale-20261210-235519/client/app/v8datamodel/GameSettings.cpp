// 2008-06 native RBX::GameSettings (inactive); evidence in native-headers/v8datamodel/GameSettings.h.
// Verified by tests/record_native_settings_items.py (unit profile: document-swap flags).
#include "v8datamodel/GameSettings.h"
#include <G3D/format.h>
#include <boost/thread/recursive_mutex.hpp>
#include <stdexcept>

namespace RBX
{
	const char sGameSettings[] = "GameSettings"; // 00838478

	// Template members the shared headers only declare (same definitions as native-classes/NetworkSettings.cpp).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}

	template<typename Class, const char* ClassName>
	GlobalSettingsItem<Class, ClassName>* GlobalSettingsItem<Class, ClassName>::sing = NULL; // 0096dd10

	// 005bf580: the 2008 item names itself after its class and refuses a second instance.
	template<typename Class, const char* ClassName>
	GlobalSettingsItem<Class, ClassName>::GlobalSettingsItem()
	{
		setName(ClassName);
		if (sing)
			throw std::runtime_error(G3D::format("singleton %s already exists", ClassName));
		sing = this;
	}

	// 005bf1f0 (deleting 005bf7e0).
	template<typename Class, const char* ClassName>
	GlobalSettingsItem<Class, ClassName>::~GlobalSettingsItem()
	{
		sing = NULL;
	}

	// 0044bee0 (emitted with the application module that first asks for the item): create the item on first use and
	// parent it to the GlobalSettings service; the item's constructor publishes itself through sing.
	template<typename Class, const char* ClassName>
	Class& GlobalSettingsItem<Class, ClassName>::singleton()
	{
		boost::recursive_mutex::scoped_lock lock(GlobalSettings::mutex);
		if (!sing)
		{
			boost::shared_ptr<Class> item = Creatable<Instance>::create<Class>();
			item->setParent(GlobalSettings::singleton().get());
		}
		return *static_cast<Class*>(sing);
	}

	// Dynamic initializers 007f5560..007f5620, in this order (Functionality 5 = STANDARD).
	static Reflection::BoundProp<bool, 1> prop_FunnyPhysics("FunnyPhysics", "Debug", &GameSettings::funnyPhysics, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<int, 1> prop_ChatHistory("ChatHistory", "Online", &GameSettings::chatHistory, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<int, 1> prop_ChatScrollLength("ChatScrollLength", "Online", &GameSettings::chatScrollLength, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_SoundEnabled("SoundEnabled", "Sound", &GameSettings::soundEnabled, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_SoftwareSound("SoftwareSound", "Sound", &GameSettings::softwareSound, Reflection::PropertyDescriptor::STANDARD);

	GameSettings::GameSettings()
		: chatHistory(50),
		  chatScrollLength(5),
		  soundEnabled(true),
		  softwareSound(false),
		  funnyPhysics(false)
	{
		setName("Game Options");
	}
}

template RBX::GameSettings& RBX::GlobalSettingsItem<RBX::GameSettings, RBX::sGameSettings>::singleton();

// 0044d560 ?create@Creator@?$FactoryProduct@VGameSettings@RBX@@VItem@GlobalSettings@2@$1?sGameSettings@2@3QBDB@RBX@@UBE?AV?$shared_: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "util/Object.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::GameSettings, RBX::GlobalSettings::Item, RBX::sGameSettings>::Creator::create() const;

// INFERRED: layout of the BoundProp object as seen by the atexit destructor:
// vtable at +0x00, a heap-owned pointer at +0x18.
struct BoundPropLayout {
    void* vtable;
    int pad[5];
    void* owned;
};

extern "C" BoundPropLayout g_00977734;
// INFERRED: base-class vtable symbol written back during destruction
extern "C" void* g_0080b730[];

extern "C" void __cdecl fn_007fe600(void)
{
    // INFERRED: the dynamic atexit destructor deletes the owned member, then resets the vtable
    void* p = g_00977734.owned;
    if (p) {
        ::operator delete(p);
    }
    g_00977734.vtable = (void*)g_0080b730;
}

// INFERRED: the disassembly names GameSettings::GameSettings and shared_ptr<Script>
// constructors, which look like identical-code-folded twins of the Team ones.
// The real vendor body is the Creatable<Instance>::create<T>() template:
//     return boost::shared_ptr<T>(new T(), Deleter());
// I assume Team.h declares Creatable<Instance> with that template body, so an
// explicit instantiation produces this function.
// The headers were not visible, so this was not compiled or checked against the bytes.
template boost::shared_ptr<RBX::GameSettings> RBX::Creatable<RBX::Instance>::create<RBX::GameSettings>();

extern "C" char g_00838578[];   // INFERRED: unnamed global at 0x00838578 in the original
extern "C" char g_00838588[];   // INFERRED: unnamed global at 0x00838588 in the original
extern "C" char g_00838598[];   // INFERRED: unnamed global at 0x00838598 in the original
extern "C" char g_008385a8[];   // INFERRED: unnamed global at 0x008385a8 in the original
extern "C" char g_008385b8[];   // INFERRED: unnamed global at 0x008385b8 in the original
extern "C" char g_008385c8[];   // INFERRED: unnamed global at 0x008385c8 in the original
extern "C" char g_008385d8[];   // INFERRED: unnamed global at 0x008385d8 in the original
extern "C" char g_008385e0[];   // INFERRED: unnamed global at 0x008385e0 in the original
extern "C" char g_008385e8[];   // INFERRED: unnamed global at 0x008385e8 in the original
extern "C" char g_008385f4[];   // INFERRED: unnamed global at 0x008385f4 in the original
// INFERRED: object is a multi-vtable class (vtables at 0x00,0x10,0x14,0x20,0x24,0x44,0x64,0x84,0xa4,0xc4); this is a destructor-style vtable reset followed by a tail call to the base-class routine.
extern "C" void fn_005bf0d0(void* self);

struct Local_005bf1f0
{
    unsigned long data[0x31];
};

extern "C" unsigned long g_0096dd10;

extern "C" void fn_005bf1f0(Local_005bf1f0* self)
{
    self->data[0] = ((int)&g_008385f4);
    self->data[4] = ((int)&g_008385e8);
    self->data[5] = ((int)&g_008385e0);
    self->data[8] = ((int)&g_008385d8);
    self->data[9] = ((int)&g_008385c8);
    self->data[17] = ((int)&g_008385b8);
    self->data[25] = ((int)&g_008385a8);
    self->data[33] = ((int)&g_00838598);
    self->data[41] = ((int)&g_00838588);
    self->data[49] = ((int)&g_00838578);
    g_0096dd10 = 0;
    fn_005bf0d0(self);
}
