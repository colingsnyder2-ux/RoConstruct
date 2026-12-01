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

extern "C" char g_0084616c[];
extern "C" char g_0084617c[];
extern "C" char g_0084618c[];
extern "C" char g_0084619c[];
extern "C" char g_008461ac[];
extern "C" char g_008461bc[];
extern "C" char g_008461cc[];
extern "C" char g_008461d4[];
extern "C" char g_008461dc[];
extern "C" char g_008461ec[];

// INFERRED: 1-arg __thiscall helpers take ecx only (no edx use).
extern "C" void __fastcall fn_00682b40(void* list);
extern "C" void __cdecl fn_006a067a(void* p);
extern "C" void __fastcall fn_0062ba70(void* self);

extern "C" void __fastcall fn_0062c1c0(char* self, int unusedEdx)
{
    void* list = self + 0x130;

    *(unsigned int*)(self + 0x000) = (unsigned int)g_008461ec;
    *(unsigned int*)(self + 0x010) = (unsigned int)g_008461dc;
    *(unsigned int*)(self + 0x014) = (unsigned int)g_008461d4;
    *(unsigned int*)(self + 0x020) = (unsigned int)g_008461cc;
    *(unsigned int*)(self + 0x024) = (unsigned int)g_008461bc;
    *(unsigned int*)(self + 0x044) = (unsigned int)g_008461ac;
    *(unsigned int*)(self + 0x064) = (unsigned int)g_0084619c;
    *(unsigned int*)(self + 0x084) = (unsigned int)g_0084618c;
    *(unsigned int*)(self + 0x0a4) = (unsigned int)g_0084617c;
    *(unsigned int*)(self + 0x0c4) = (unsigned int)g_0084616c;

    fn_00682b40(list);
    fn_006a067a(*(void**)list);
    fn_0062ba70(self);
}

extern "C" char g_0084616c[];   // INFERRED: unnamed global at 0x0084616c in the original
extern "C" char g_0084617c[];   // INFERRED: unnamed global at 0x0084617c in the original
extern "C" char g_0084618c[];   // INFERRED: unnamed global at 0x0084618c in the original
extern "C" char g_0084619c[];   // INFERRED: unnamed global at 0x0084619c in the original
extern "C" char g_008461ac[];   // INFERRED: unnamed global at 0x008461ac in the original
extern "C" char g_008461bc[];   // INFERRED: unnamed global at 0x008461bc in the original
extern "C" char g_008461cc[];   // INFERRED: unnamed global at 0x008461cc in the original
extern "C" char g_008461d4[];   // INFERRED: unnamed global at 0x008461d4 in the original
extern "C" char g_008461dc[];   // INFERRED: unnamed global at 0x008461dc in the original
extern "C" char g_008461ec[];   // INFERRED: unnamed global at 0x008461ec in the original
#include <string>
#include <new>

extern "C" void __fastcall fn_0062c820(void* self, int unusedEdx);
extern "C" void __fastcall fn_0061a200(void* self, int unusedEdx);
extern "C" void __fastcall fn_0055af90(void* self, int unusedEdx, const std::string& value);
// INFERRED: destructors of the base and list members, only run on the EH unwind path.
extern "C" void __fastcall fn_0062c800(void* self, int unusedEdx);
extern "C" void __fastcall fn_0061a1f0(void* self, int unusedEdx);

struct Local_0062ccd0_Base {
    unsigned char data[0x12f];
    __forceinline Local_0062ccd0_Base() { fn_0062c820(this, 0); }
    __forceinline ~Local_0062ccd0_Base() { fn_0062c800(this, 0); }
    __forceinline void setName(const std::string& s) { fn_0055af90(this, 0, s); }
};

struct Local_0062ccd0_Tool {
    unsigned char data[4];
    __forceinline Local_0062ccd0_Tool() { fn_0061a200(this, 0); }
    __forceinline ~Local_0062ccd0_Tool() { fn_0061a1f0(this, 0); }
};

struct Local_0062ccd0_Setup {
    __forceinline Local_0062ccd0_Setup(void* p) {
        unsigned char* b = static_cast<unsigned char*>(p);
        *reinterpret_cast<unsigned long*>(b) = (unsigned long)&g_008461ec;
        *reinterpret_cast<unsigned long*>(b + 0x10) = (unsigned long)&g_008461dc;
        *reinterpret_cast<unsigned long*>(b + 0x14) = (unsigned long)&g_008461d4;
        *reinterpret_cast<unsigned long*>(b + 0x20) = (unsigned long)&g_008461cc;
        *reinterpret_cast<unsigned long*>(b + 0x24) = (unsigned long)&g_008461bc;
        *reinterpret_cast<unsigned long*>(b + 0x44) = (unsigned long)&g_008461ac;
        *reinterpret_cast<unsigned long*>(b + 0x64) = (unsigned long)&g_0084619c;
        *reinterpret_cast<unsigned long*>(b + 0x84) = (unsigned long)&g_0084618c;
        *reinterpret_cast<unsigned long*>(b + 0xa4) = (unsigned long)&g_0084617c;
        *reinterpret_cast<unsigned long*>(b + 0xc4) = (unsigned long)&g_0084616c;
    }
};

// INFERRED: the service object at 0x973e8c; vtable slot 3 registers the stand.
struct Local_0062ccd0_Service {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void registerStand(void* p, const bool* flag) = 0;
};

extern Local_0062ccd0_Service* g_00973e8c;

struct Local_0062ccd0_Stand : Local_0062ccd0_Base {
    Local_0062ccd0_Setup setup;
    Local_0062ccd0_Tool tool;
    __forceinline Local_0062ccd0_Stand() : Local_0062ccd0_Base(), setup(this), tool() {
        {
            std::string name("FlagStandService");
            setName(name);
        }
        bool enabled = false;
        g_00973e8c->registerStand(reinterpret_cast<unsigned char*>(this) + 0x14, &enabled);
    }
};

extern "C" Local_0062ccd0_Stand* __fastcall fn_0062ccd0(Local_0062ccd0_Stand* self, int unusedEdx)
{
    return new (self) Local_0062ccd0_Stand();
}

// 0062c0c0 ?remove@?$list@PAVFlagStand@RBX@@V?$allocator@PAVFlagStand@RBX@@@std@@@std@@QAEXABQAVFlagStand@RBX@@@Z:
// explicit member instantiation of std::list<FlagStand*>::remove (150 B). Identity: registry decorated name
// (identity-closure, unique body); the body sits in the FlagStandService object range (0062c0c0..0062c2e0, next to
// FindClosestEmptyStandForFlag 0062c2e0) and erases through the pointer-list erase 005888f0. The list is
// FlagStandService::flagStands (v8datamodel/FlagStandService.h); UnregisterFlagStand calls remove.
#include <list>

namespace RBX { class FlagStand; }

template void std::list<RBX::FlagStand *, std::allocator<RBX::FlagStand *> >::remove(RBX::FlagStand * const &); // 0062c0c0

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
