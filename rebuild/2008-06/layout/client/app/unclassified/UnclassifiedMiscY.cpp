// INFERRED: cdecl with 4 stack args; ecx at the call is leftover arg3, not a real this.
extern "C" int __fastcall fn_0046a010(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, float a6);

extern "C" int fn_0046a100(int a1, int a2, int a3, int a4)
{
    return fn_0046a010((void*)a3, 0, a1, a2, a3, a4, 6, 0.0f);
}

// INFERRED: the two MSVCR90 imports are called through function-pointer slots
// (0x802878 = type_info::operator==, 0x802864 = std::bad_cast ctor), as in the analog.
extern void (__thiscall *construct_bad_cast)(void *, const char *);
extern bool (__thiscall *type_info_equal)(const void *, const void *);

// INFERRED: the constants in the disassembly are relocated data addresses, so they are
// declared as extern symbols instead of literal integers.
// 0x929614: type_info of the empty any placeholder
extern "C" char g_00929614[];
// 0x92bef8: type_info of the requested type
extern "C" char g_00937010[];
// 0x80ba2c: vtable of bad_any_cast
extern "C" char g_0080ba2c[];

// boost::throw_exception<boost::bad_any_cast>(const bad_any_cast&) at 0x0040a3f0
extern "C" __declspec(noreturn) void __cdecl fn_0040a3f0(const void *);

struct Holder
{
    virtual ~Holder();
    virtual const void *type() const;
};

// INFERRED: stands in for boost::bad_any_cast (derived from std::bad_cast)
struct BadCast
{
    unsigned long storage[3];
    BadCast();
    ~BadCast();
};

inline BadCast::BadCast()
{
    construct_bad_cast(this, "bad cast");
    storage[0] = reinterpret_cast<unsigned long>(g_0080ba2c);
}

extern "C" void *__cdecl fn_00491690(Holder **operand)
{
    if (operand)
    {
        const void *type = *operand
            ? (*operand)->type()
            : static_cast<const void *>(g_00929614);

        if (type_info_equal(type, static_cast<const void *>(g_00937010)))
        {
            void *result = reinterpret_cast<char *>(*operand) + 4;
            if (result)
                return result;
        }
    }

    BadCast error;
    fn_0040a3f0(&error);
}

// INFERRED: type_info object at 0x946340 for the Tuple type.
extern "C" const char g_00946340[];

// INFERRED: file-local stand-in for RBX::Reflection::Type; ctor (0x56bd90) and dtor
// (reached through the atexit stub at 0x7fd2e0) are external.
struct Local_0056d020
{
    unsigned char data[16];
    Local_0056d020(const char* name, const void* typeInfo);
    ~Local_0056d020();
};

extern "C" const Local_0056d020* fn_0056d020()
{
    static Local_0056d020 instance("Tuple", g_00946340);
    return &instance;
}

extern "C" char g_0080b730[];   // INFERRED: unnamed global at 0x0080b730 in the original
// INFERRED: static BoundProp<TextureId,1> destructor frees a heap pointer member
// (global at 0x97be78), then resets a vtable pointer (global at 0x97be5c = ((int)&g_0080b730)).
// Modeled as raw globals since the BoundProp layout is not available here.
extern "C" void fn_006a067a(void* p);

struct BoundPropTexLayout {
    void* vtbl;                 // at 0x97be5c
    char pad[0x18 - 4];
    void* heapPtr;              // at 0x97be78
};

extern BoundPropTexLayout g_prop_SkyRt;

static void __cdecl dtor_prop_SkyRt()
{
    if (g_prop_SkyRt.heapPtr)
        fn_006a067a(g_prop_SkyRt.heapPtr);
    g_prop_SkyRt.vtbl = (void*)((int)&g_0080b730);
}

#include <windows.h>

// INFERRED: RBX::VistaAPIs::~VistaAPIs (util/FileSystem.cpp); HMODULE handle at offset +4.
extern "C" void __fastcall fn_005a7770(void* self, int unusedEdx)
{
    HMODULE hModule = *reinterpret_cast<HMODULE*>(static_cast<char*>(self) + 4);
    if (hModule)
        FreeLibrary(hModule);
}

extern "C" void* fn_006a0920(unsigned int size);

struct Local_006188e0_Base {};
struct Local_006188e0_Obj : virtual public Local_006188e0_Base {};

typedef int (Local_006188e0_Obj::*Local_006188e0_GetFn)() const;
typedef void (Local_006188e0_Obj::*Local_006188e0_SetFn)(int);

struct Local_006188e0_GetSet {
    virtual bool isReadOnly() const = 0;
    virtual bool isWriteOnly() const = 0;
    virtual int getValue(const void*) const = 0;
    virtual void setValue(void*, const int&) const = 0;
};

struct Local_006188e0_GetSetImpl : public Local_006188e0_GetSet {
    Local_006188e0_GetFn get;
    Local_006188e0_SetFn set;

    Local_006188e0_GetSetImpl(Local_006188e0_GetFn g, Local_006188e0_SetFn s)
        : Local_006188e0_GetSet(), get(g), set(s) {}

    static void* operator new(unsigned int sz) { return fn_006a0920(sz); }
    static void operator delete(void*) {}

    virtual bool isReadOnly() const { return false; }
    virtual bool isWriteOnly() const { return false; }
    virtual int getValue(const void* o) const { return (((const Local_006188e0_Obj*)o)->*get)(); }
    virtual void setValue(void* o, const int& v) const { (((Local_006188e0_Obj*)o)->*set)(v); }
};

struct Local_006188e0_AutoPtr {
    Local_006188e0_GetSet* _Myptr;
    Local_006188e0_AutoPtr* set(Local_006188e0_GetSet* p) { _Myptr = p; return this; }
};

extern "C" Local_006188e0_AutoPtr* fn_006188e0(Local_006188e0_AutoPtr* __restrict out, Local_006188e0_GetFn get, Local_006188e0_SetFn set)
{
    int volatile dummy = 0;
    return out->set(new Local_006188e0_GetSetImpl(get, set));
}

#include <typeinfo>

// INFERRED: 0x009329e0 is the type_info object of the stored functor type
// (boost::function-style functor manager for a trivially copyable 8-byte functor).
extern "C" const std::type_info g_typeinfo_009329e0;

// INFERRED: arguments are (in, out, op) with op: 0 = clone, 1 = move/no-op,
// 2 = check type (in holds a type_info*), 3 = get type.
extern "C" void fn_0045c410(void** in, void** out, int op)
{
    if (op == 3)
    {
        *(const std::type_info**)out = &g_typeinfo_009329e0;
        return;
    }
    if (op == 0)
    {
        if (out)
        {
            out[0] = in[0];
            out[1] = in[1];
        }
        return;
    }
    if (op == 1)
        return;

    const std::type_info* t = (const std::type_info*)in[0];
    if (*t == g_typeinfo_009329e0)
        in[0] = out;
    else
        in[0] = 0;
}

// 2008-06 native FactoryProduct<C, D, N>::creator static members: their dynamic initializers (??__E?creator@...)
// and atexit destructors (??__F?creator@...) in 007ee760..007fe8b0 (inactive). The donor 2007 util/Object.h defines
// Creator()/~Creator() and `creator` in the header; the native util/Object.h only declares them, so this unit is
// their definition (the pattern of AppUnit400_2008Creators.cpp for Creator::create()). Creator() ends with
// isConstructed = 666: iOS 2013 Object.h asserts Creator::wasConstructed() (isConstructed == 0x29a) and each 2008
// initializer stores 0x29a to its own instantiation. Byte-proved per class by native_creator_gate.py.
#include "v8datamodel/Accoutrement.h"
#include "v8tree/Instance.h"
#include "v8datamodel/Backpack.h"
#include "v8datamodel/Hopper.h"
#include "v8datamodel/BodyMovers.h"
#include "v8datamodel/BodyColors.h"
#include "v8datamodel/Clothing.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "reflection/Metadata.h"
#include "v8datamodel/ClickDetector.h"
#include "v8datamodel/UserController.h"
#include "v8datamodel/DebrisService.h"
#include "v8datamodel/DebugSettings.h"
#include "v8datamodel/Explosion.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Flag.h"
#include "v8datamodel/Tool.h"
#include "v8datamodel/ForceField.h"
#include "v8datamodel/GameSettings.h"
#include "v8datamodel/GeometryService.h"
#include "v8datamodel/Feature.h"
#include "humanoid/Humanoid.h"
#include "v8datamodel/Lighting2008.h"
#include "script/Script.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/PVInstance.h"
#include "v8datamodel/JointInstance.h"
#include "v8datamodel/Value.h"
#include "v8datamodel/Rocket.h"
#include "script/ScriptContext.h"
#include "v8datamodel/Seat.h"
#include "v8datamodel/Sky.h"
#include "v8datamodel/SpawnLocation.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/SpecialShape.h"
#include "v8datamodel/Team.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/TimerService.h"
#include "v8datamodel/Visit.h"

namespace RBX
{
	template<typename Class, typename DerivedClass, const char* ClassName>
	const Name& FactoryProduct<Class, DerivedClass, ClassName>::className()
	{
		return Name::declare<ClassName>();
	}

	template<typename Class, typename DerivedClass, const char* ClassName>
	FactoryProduct<Class, DerivedClass, ClassName>::Creator::Creator()
	{
		getCreators()[&className()] = this;
		isConstructed = 666;
	}

	template<typename Class, typename DerivedClass, const char* ClassName>
	FactoryProduct<Class, DerivedClass, ClassName>::Creator::~Creator()
	{
		getCreators().erase(&className());
	}

	template<typename Class, typename DerivedClass, const char* ClassName>
	const typename FactoryProduct<Class, DerivedClass, ClassName>::Creator FactoryProduct<Class, DerivedClass, ClassName>::creator;
}

// One explicit instantiation per class (getCreator() is public; creator is private): it instantiates that class's creator object, initializer and atexit destructor.
template const RBX::ICreator& RBX::FactoryProduct<RBX::Accoutrement, RBX::Instance, RBX::sAccoutrement>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Backpack, RBX::Hopper, RBX::sBackpack>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::BodyAngularVelocity, RBX::BodyMover, RBX::sBodyAngularVelocity>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::BodyColors, RBX::CharacterAppearance, RBX::sBodyColors>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::BodyForce, RBX::BodyMover, RBX::sBodyForce>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::BodyGyro, RBX::BodyMover, RBX::sBodyGyro>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::BodyPosition, RBX::BodyMover, RBX::sBodyPosition>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::BodyThrust, RBX::BodyMover, RBX::sBodyThrust>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::BodyVelocity, RBX::BodyMover, RBX::sBodyVelocity>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Camera, RBX::Instance, RBX::sCamera>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::ChangeHistoryService, RBX::Instance, RBX::sChangeHistoryService>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Reflection::Metadata::Class, RBX::Reflection::Metadata::Item, RBX::Reflection::Metadata::sClass>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Reflection::Metadata::Classes, RBX::Instance, RBX::Reflection::Metadata::sClasses>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::ClickDetector, RBX::Instance, RBX::sClickDetector>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Clothing, RBX::CharacterAppearance, RBX::sClothing>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::ControllerService, RBX::Instance, RBX::sControllerService>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::DebrisService, RBX::Instance, RBX::sDebrisService>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::DebugSettings, RBX::GlobalSettings::Item, RBX::sDebugSettings>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Reflection::Metadata::Events, RBX::Reflection::Metadata::Members, RBX::Reflection::Metadata::sEvents>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Explosion, RBX::Instance, RBX::sExplosion>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::FlagStandService, RBX::Instance, RBX::sFlagStandService>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::FlagStand, RBX::PartInstance, RBX::sFlagStand>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Flag, RBX::Tool, RBX::sFlag>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::ForceField, RBX::Instance, RBX::sForceField>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Reflection::Metadata::Functions, RBX::Reflection::Metadata::Members, RBX::Reflection::Metadata::sFunctions>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::GameSettings, RBX::GlobalSettings::Item, RBX::sGameSettings>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::GeometryService, RBX::Instance, RBX::sGeometryService>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Hat, RBX::Accoutrement, RBX::sHat>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Hole, RBX::Feature, RBX::sHole>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::HopperBin, RBX::BackpackItem, RBX::sHopperBin>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Humanoid, RBX::Instance, RBX::sHumanoid>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::LegacyHopperService, RBX::Hopper, RBX::sLegacyHopperService>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Lighting, RBX::Instance, RBX::sLighting>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::LocalScript, RBX::Script, RBX::sLocalScript>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Reflection::Metadata::Member, RBX::Reflection::Metadata::Item, RBX::Reflection::Metadata::sMember>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::ModelInstance, RBX::PVInstance, RBX::sModel>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::MotorFeature, RBX::Feature, RBX::sMotorFeature>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Motor, RBX::JointInstance, RBX::sMotor>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::ObjectValue, RBX::Instance, RBX::sObjectValue>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Pants, RBX::Clothing, RBX::sPants>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::PartInstance, RBX::PVInstance, RBX::sPart>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Reflection::Metadata::Properties, RBX::Reflection::Metadata::Members, RBX::Reflection::Metadata::sProperties>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Rocket, RBX::BodyMover, RBX::sRocket>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::ScriptContext, RBX::Instance, RBX::sScriptContext>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Script, RBX::Instance, RBX::sScript>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Seat, RBX::PartInstance, RBX::sSeat>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::ShirtGraphic, RBX::CharacterAppearance, RBX::sShirtGraphic>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Shirt, RBX::Clothing, RBX::sShirt>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Skin, RBX::CharacterAppearance, RBX::sSkin>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Sky, RBX::Instance, RBX::sSky>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::SpawnLocation, RBX::PartInstance, RBX::sSpawnLocation>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::SpawnerService, RBX::Instance, RBX::sSpawnerService>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::SpecialShape, RBX::Instance, RBX::sSpecialShape>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::StarterPackService, RBX::Hopper, RBX::sStarterPackService>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Team, RBX::Instance, RBX::sTeam>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Teams, RBX::Instance, RBX::sTeams>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::TimerService, RBX::Instance, RBX::sTimerService>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Tool, RBX::BackpackItem, RBX::sTool>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::VelocityMotor, RBX::JointInstance, RBX::sVelocityMotor>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Visit, RBX::Instance, RBX::sVisit>::getCreator();
