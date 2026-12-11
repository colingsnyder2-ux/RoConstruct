// 2008-06 native RBX::Humanoid (inactive): one original unit (005d74a0..005dccxx; initializers 007f62d0..007f6950,
// atexit 007ff300..007ff660). Evidence in native-headers/humanoid/Humanoid2008.h; verified by
// tests/record_native_humanoid2008.py. Bodies after the donor tools/rbxgs Humanoid.cpp where the 2008 bytes agree.
#include "humanoid/Humanoid2008.h"
#include "v8tree/Service.h"
#include "util/Object.h"
#include "v8datamodel/ModelInstance.h"
#include "AppDraw/DrawAdorn.h"
#include "Network/Players.h"   // findLocalCharacter 0049aca0 (getLocalHumanoidFromContext 005d9bb0)
#include <G3D/g3dmath.h>
#include "v8datamodel/PartInstance.h"   // getIntendedMovementVector(bool) 005d9a50: getCoordinateFrame 00598cb0
#include "v8datamodel/Workspace.h"      // native (read only): getWorldIfInWorkspace 005a3390, findWorkspace 005a3380
#include "v8datamodel/Camera.h"         // native (read only): getCameraSubject 005cc420, setCameraSubject 005cde10
#include "v8kernel/Kernel.h"            // donor: insertConnector2ndPass 005fad50 / removeConnector2ndPass 005fad80
#include "v8datamodel/Teams.h"          // native (read only): getTeamColorForHumanoid 005d6180
#include "util/Color.h"                 // Color::lightGreen 005d7560
#include "RbxGraphics/Adorn.h"

namespace RBX
{
	char sHumanoid[] = "Humanoid"; // 009537e8 (.data; doDeclare 0048a2c0, classDescriptor 005c0860)

	// Template members the shared headers only declare (same definitions as Seat.cpp / NetworkPlayer.cpp).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}

	namespace Reflection
	{
		// Declared (not defined) in reflection/reflection.h (same definition as NetworkPlayers.cpp).
		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 2>::BoundFuncDesc(
			typename BoundFuncDesc<Class, Function, 2>::FunctionSig function,
			const char* name,
			const char* arg1Name,
			const char* arg2Name,
			Security security)
			: FuncDesc<Class>(name, security),
			  function(function),
			  default1(),
			  default2()
		{
			declareSignature(arg1Name, arg2Name);
		}
	}

	// Dynamic initializers 007f62d0..007f6950, in this order (descriptor statics 0097a2..0097a6). The PartInstance
	// reference properties Torso / LeftLeg / RightLeg / WalkToPart (007f62d0..007f63f0) are defined in
	// Humanoid2008Parts.cpp with the bodies that need a complete PartInstance.
	// dup5: class RBX::Reflection::PropDescriptor<class RBX::Humanoid,class G3D::Vector3> RBX::propWalkToPoint defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here // 0097a4cc
	// dup5: class RBX::Reflection::PropDescriptor<class RBX::Humanoid,class G3D::Vector3> RBX::propWalkDirection defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here // 0097a4e8
	// dup5: class RBX::Reflection::PropDescriptor<class RBX::Humanoid,float> RBX::propWalkRotationalVelocity defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here // 0097a2d8
	// dup5: class RBX::Reflection::PropDescriptor<class RBX::Humanoid,bool> RBX::propJump defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here                       // 0097a26c
	// dup5: class RBX::Reflection::PropDescriptor<class RBX::Humanoid,class G3D::Vector3> RBX::propTargetPoint defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here // 0097a4b0
	// dup5: class RBX::Reflection::PropDescriptor<class RBX::Humanoid,bool> RBX::propSit defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here                           // 0097a3ec
	// dup5: class RBX::Reflection::PropDescriptor<class RBX::Humanoid,bool> RBX::propStrafe defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here               // 0097a5c0
	// dup5: class RBX::Reflection::PropDescriptor<class RBX::Humanoid,float> RBX::propHealth defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here                    // 0097a460
	// dup5: class RBX::Reflection::PropDescriptor<class RBX::Humanoid,float> RBX::propMaxHealth defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here       // 0097a3d0

	// TakeDamage 007f67b0 and MoveTo 007f67f0 push security 0 (NeedTrustedCaller).
	static Reflection::BoundFuncDesc<Humanoid, void(float), 1> func_TakeDamage(&Humanoid::takeDamage, "TakeDamage", "amount", Reflection::FunctionDescriptor::NeedTrustedCaller); // 0097a288
	Reflection::BoundFuncDesc<Humanoid, void(G3D::Vector3, boost::shared_ptr<Instance>), 2> func_MoveTo(&Humanoid::moveTo2, "MoveTo", "location", "part", Reflection::FunctionDescriptor::NeedTrustedCaller); // 0097a408

	// dup5: public: __thiscall RBX::Humanoid::Humanoid(void) defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here

	// dup5: public: virtual __thiscall RBX::Humanoid::~Humanoid(void) defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here

	// dup5: private: virtual bool __thiscall RBX::Humanoid::askSetParent(class RBX::Instance const *)const  defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here

	// dup5: public: static class RBX::ModelInstance * __cdecl RBX::Humanoid::getCharacterFromHumanoid(class RBX: defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here

	// 005d76d0 (127 bytes): std::string("Torso") from 00832a1c, getParent (+0x104)->findFirstChildByName 00557950, then
	// __RTDynamicCast(Instance 0092907c -> PartInstance 0092dd50). No parent test and no cache (getTorso 005d8b10 caches).
	// dup5: public: class RBX::PartInstance * __thiscall RBX::Humanoid::getTorsoSlow(void)const  defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here

	// 005d9a20 (45 bytes): dynamic_cast<const ModelInstance*> then a tail jump to ModelInstance::findModifierOfType<Humanoid>
	// 005d8690 (member template in the native v8datamodel/ModelInstance.h since batch 16).
	// dup5: public: static class RBX::Humanoid * __cdecl RBX::Humanoid::modelIsCharacter(class RBX::Instance con defined in native-classes/HumanoidStatics2008.cpp (obj HumanoidStatics2008.obj); definition dropped here

	// 005d9bb0 (54 bytes): Network::Players::findLocalCharacter 0049aca0, then modelIsCharacter inlined.
	// dup5: public: static class RBX::Humanoid * __cdecl RBX::Humanoid::getLocalHumanoidFromContext(class RBX::I defined in native-classes/HumanoidStatics2008.cpp (obj HumanoidStatics2008.obj); definition dropped here

	// 005db560 (145 bytes, Instance slot 4). Order read from the target: Instance::onAncestorChanged 0055acc0 first,
	// Workspace::getWorldIfInWorkspace 005a3390, then the world swap. World::getKernel 005e9150 (defined in
	// AppUnit5E8_2008World.cpp as `Kernel& World::getKernel()`; this unit sees it through the donor v8world/World.h that
	// PartInstance.h includes) and the donor Kernel::removeConnector2ndPass 005fad80 / insertConnector2ndPass 005fad50 with
	// the Connector subobject (+0x130). The new state is HumanoidState::createDefault 00643280 stored through
	// auto_ptr::reset (old state deleted through slot 6 when different), then onLocalHumanoidEnteringWorkspace 005db4c0.
	// dup5: private: virtual void __thiscall RBX::Humanoid::onAncestorChanged(struct RBX::AncestorChanged const  defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here

	// 005db4c0 (151 bytes): donor onLocalHumanoidEnteringWorkspace without the render-importance calls. The target does
	// not test the Workspace pointer; each Camera access is ICameraOwner::getCamera (Workspace +0x288, slot 1).
	// dup5: private: void __thiscall RBX::Humanoid::onLocalHumanoidEnteringWorkspace(void) defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here

	// 005db680 renderMultiplayer is recovered byte-exact in HumanoidRecovery_005db680.cpp (same unit family);
	// it lives there so the two recovered bodies of this class have one definition each.

	// 005db960 (115 bytes, IRenderable slot; `this` is the IRenderable subobject +0x13c): donor body. findLocalCharacter
	// 0049aca0, modelIsCharacter inlined (findModifierOfType<Humanoid> 005d8690), Workspace::findWorkspace 005a3380,
	// getGCamera through ICameraOwner (Workspace +0x288, slot 2), renderMultiplayer 005db680.
	// dup5: private: virtual void __thiscall RBX::Humanoid::render2d(class RBX::Adorn *) defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here

	// dup5: public: class G3D::CoordinateFrame __thiscall RBX::Humanoid::getTopOfHead(void)const  defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here

	// 005d7a30 ?getRightArmGrip@Humanoid@RBX@@QBE?AVCoordinateFrame@G3D@@XZ (90 bytes; caller Tool weld "RightGrip").
	// Declared in humanoid/Humanoid2008.h. Donor tools/rbxgs
	// Humanoid.cpp body: CoordinateFrame() 004782d0, lookAt 00518b90 with target (0,-1,0) and up (0,0,-1) (-1.0f
	// 0081c3b8), translation (0,-1,0) stored at +0x24..+0x2c. A trial (2026-11-14) compiled this body against the
	// donor humanoid/Humanoid.h declaration (HumanoidStateFloor.cpp flags) and it was byte-identical to 005d7a30
	// (90/90 bytes, relocations masked; prove.py inactive_exact). The body reads no Humanoid field.
	// dup5: public: class G3D::CoordinateFrame __thiscall RBX::Humanoid::getRightArmGrip(void)const  defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here

	// 005d7a90 (placeholder func_005d7a90; caller Tool::computeDesiredState 005fd460, ToolEvents.cpp): openrbx
	// humanoid/Humanoid.cpp findRightArm. getParent (+0x104) tested first, the std::string("Right Arm") 0083c4dc built
	// only on that branch (flag byte, conditional ~basic_string), findFirstChildByName 00557950, no cast code.
	// Declared in native-headers/humanoid/Humanoid2008.h since batch 46 (measured byte-identical in batch 44).
	// dup5: public: class RBX::PartInstance * __thiscall RBX::Humanoid::findRightArm(void)const  defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here

	// dup5: public: static void __cdecl RBX::Humanoid::renderWaypoint(class RBX::Adorn *,class G3D::Vector3 cons defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here

	// dup5: private: virtual void __thiscall RBX::Humanoid::computeForce(float,bool) defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here

	// 005d9a50 (337 bytes): donor tools/rbxgs Humanoid.cpp body. walkMode +0x1b8 (3 DIRECTION_MOVE -> walkDirection
	// +0x1d0; 2 CLICK_TO_MOVE -> getTorso 005d8b10, hasWalkToPoint 005d79b0, getCoordinateFrame 00598cb0,
	// Vector3::zero 004782a0, Vector3::direction 004fab70).
	// dup5: private: class G3D::Vector3 __thiscall RBX::Humanoid::getIntendedMovementVector(bool) defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here

	// dup5: private: virtual class G3D::Vector3 __thiscall RBX::Humanoid::getIntendedMovementVector(void) defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here

	// dup5: public: class G3D::Vector3 __thiscall RBX::Humanoid::updateWalkDirection(void) defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here

	// dup5: private: virtual float __thiscall RBX::Humanoid::getIntendedRotationAboutYAxis(void) defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here

	// dup5: private: virtual void __thiscall RBX::Humanoid::onServiceProvider(class RBX::ServiceProvider const * defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here

	// dup5: public: void __thiscall RBX::Humanoid::setHealth(float) defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here

	// dup5: public: void __thiscall RBX::Humanoid::setMaxHealth(float) defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here

	// dup5: public: void __thiscall RBX::Humanoid::setWalkDirection(class G3D::Vector3 const &) defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here

	// setWalkRotationalVelocity 005dc090: inline body in humanoid/Humanoid2008.h (emitted here through the descriptor).

	// dup5: public: void __thiscall RBX::Humanoid::setWalkToPoint(class G3D::Vector3 const &) defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here

	// dup5: public: void __thiscall RBX::Humanoid::setStrafe(bool) defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here

	// dup5: public: void __thiscall RBX::Humanoid::setJump(bool) defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here

	// dup5: public: void __thiscall RBX::Humanoid::setSit(bool) defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here

	Reflection::SignalDesc<Humanoid, void(void)> Humanoid::event_Died("Died");
	Reflection::SignalDesc<Humanoid, void(float)> Humanoid::event_Running("Running", "speed");
	Reflection::SignalDesc<Humanoid, void(float)> Humanoid::event_Climbing("Climbing", "speed");
	Reflection::SignalDesc<Humanoid, void(bool)> Humanoid::event_Jumping("Jumping", "active");
	Reflection::SignalDesc<Humanoid, void(bool)> Humanoid::event_FreeFalling("FreeFalling", "active");
	Reflection::SignalDesc<Humanoid, void(bool)> Humanoid::event_GettingUp("GettingUp", "active");
	Reflection::SignalDesc<Humanoid, void(bool)> Humanoid::event_Strafing("Strafing", "active");
	Reflection::SignalDesc<Humanoid, void(bool)> Humanoid::event_FallingDown("FallingDown", "active");
	Reflection::SignalDesc<Humanoid, void(bool)> Humanoid::event_Seated("Seated", "active");
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class RBX::Reflection::SignalDescImpl<1,void __cdecl(float)>;
template class RBX::Reflection::TSignalDesc<void __cdecl(float)>;
template class std::auto_ptr<RBX::HUMAN::HumanoidState>;

// Name registrations emitted by this unit (bytes and sX relocation identity proven against the 2008-06 client).
// dup5: char * RBX::sHumanoid defined in native-classes/Humanoid2008.cpp (obj Humanoid2008.obj); definition dropped here

#define NATIVE_HUMANOID2008_DONOR_CONNECTOR
#include "v8datamodel/PartInstance.h"
#include "humanoid/HumanoidState.h"

namespace RBX {
namespace HUMAN {

// 00644670 (thiscall, ret 4): the 17 transition event ids. Case bodies are laid out in source order, not id order.
bool HumanoidState::canTransition(int event)
{
    switch (event)
    {
    case 0:  return humanoid->imDead;
    case 1:  return humanoid->getJump();
    case 4:  return humanoid->getSit();
    case 5:  return !humanoid->getSit();
    case 6:  return tipped();
    case 7:  return upright();
    case 8:  return floorFound;
    case 9:  return !floorFound;
    case 2:  return humanoid->getStrafe();
    case 3:  return !humanoid->getStrafe();
    case 11: return floorPart.get() != NULL;
    case 10: return floorPart.get() == NULL;
    case 12: return onFloorStep();
    case 13: return !onFloorStep();
    case 15: return value0c <= 0.0f;
    case 14: return flag11;
    case 16: return sub_00643eb0();
    default: return false;
    }
}

}
}

// INFERRED: source/target RTTI types are unknown; polymorphic stand-ins are used
// so the compiler emits a ___RTDynamicCast(obj, 0, src, dst, 0) call.
struct FnBase005d9db0 {
    virtual ~FnBase005d9db0();
};

struct FnDerived005d9db0 : public FnBase005d9db0 {
};

// INFERRED: owner object with a polymorphic pointer at +0x104
struct FnSelf005d9db0 {
    char pad[0x104];
    FnBase005d9db0* obj;
};

// INFERRED: 8-byte bound callback passed by value (matches boost::bind(&collectAllDescendantCharacterPrims, _1, boost::ref(primitives))).
struct Local_005d9db0_Bind {
    void (*fn)();
    int arg;
};

extern "C" int __fastcall fn_005d8540(void* self, Local_005d9db0_Bind cb);
extern "C" void fn_005d9d10();

extern "C" void __fastcall fn_005d9db0(FnSelf005d9db0* self, int unusedEdx, int arg)
{
    if (self) {
        FnDerived005d9db0* d = dynamic_cast<FnDerived005d9db0*>(self->obj);
        if (d) {
            Local_005d9db0_Bind cb = { &fn_005d9d10, arg };
            fn_005d8540(d, cb);
        }
    }
}

#include <stdlib.h>

// INFERRED: Three-word values represent member-function pointers.
struct MemberPointer {
    void (*function)();
    int adjustment;
    int virtualOffset;
};

extern "C" void fn_005dc0c0();
extern "C" void fn_005d7510();
extern "C" void __cdecl fn_007ff420();
extern "C" char g_0097a4cc;

extern "C" void __fastcall fn_005da640(
    void* self, int unusedEdx, const char* name, const char* category,
    MemberPointer first, MemberPointer second, int flags);

extern "C" void __cdecl fn_007f6450()
{
    // INFERRED: Member-pointer roles and object type are unknown.
    MemberPointer second = { fn_005dc0c0, -332, 0 };
    MemberPointer first = { fn_005d7510, -332, 0 };

    fn_005da640(&g_0097a4cc, -332, "WalkToPoint", "Control", first, second, 4);
    atexit(fn_007ff420);
}

// INFERRED: Three-word values represent member function pointers.
struct MemberFunction {
    void (__cdecl *function)();
    int adjustment;
    int virtualBase;
};

extern "C" char g_0097a4e8;
extern "C" void __cdecl fn_005d74d0();
extern "C" void __cdecl fn_005dbf80();
extern "C" void __cdecl fn_007ff400();

extern "C" int __fastcall fn_005da710(
    void* self, int unusedEdx, const char* name, const char* category,
    MemberFunction getter, MemberFunction setter, int flags);

extern "C" void __cdecl fn_007f64b0()
{
    MemberFunction getter = { fn_005d74d0, -332, 0 };
    MemberFunction setter = { fn_005dbf80, -332, 0 };
    fn_005da710(&g_0097a4e8, -332, "WalkDirection", "Control", setter, getter, 4);
    atexit(fn_007ff400);
}

// INFERRED: 12-byte by-value accessor, shaped like an MSVC member-function pointer
// for a class with virtual inheritance: {address, this-adjust, vbtable offset}.
struct MemberPtr12 {
    void* fn;
    int adj;
    int vb;
};

extern "C" int __fastcall fn_005da7e0(void* self, int unusedEdx, const char* name, const char* category, MemberPtr12 a, MemberPtr12 b, int flags);

extern "C" void fn_005dc090();
extern "C" void fn_005d7500();
extern "C" void fn_007ff3e0();

// INFERRED: global property descriptor object at 0x0097a2d8
extern "C" char g_0097a2d8[];

extern "C" void fn_007f6510()
{
    MemberPtr12 a;
    a.fn = (void*)&fn_005dc090;
    a.adj = -332;
    a.vb = 0;

    MemberPtr12 b;
    b.fn = (void*)&fn_005d7500;
    b.adj = -332;
    b.vb = 0;

    fn_005da7e0(g_0097a2d8, -332, "WalkRotationalVelocity", "Control", b, a, 4);
    atexit((void (__cdecl*)())fn_007ff3e0);
}

// INFERRED: 12-byte by-value descriptor (function pointer, this-adjust, zero), passed on the stack
struct Local_007f6570 {
    void* fn;
    int adj;
    int zero;
};

extern "C" void fn_005dc270();
extern "C" void fn_005d7520();
extern "C" void fn_007ff3c0();
extern "C" char g_0097a26c[];

// INFERRED: the 9 stack arguments are two strings, two 12-byte structs and the int 4
extern "C" int __fastcall fn_005da8b0(void* self, int unusedEdx,
                                      const char* name, const char* group,
                                      Local_007f6570 b, Local_007f6570 a, int flags);

extern "C" void fn_007f6570()
{
    // INFERRED: edx still holds the adjust value (-332) at the call, so it is passed as the dummy edx
    const int adj = -332;

    Local_007f6570 a;
    a.fn = (void*)fn_005dc270;
    a.adj = adj;
    a.zero = 0;

    Local_007f6570 b;
    b.fn = (void*)fn_005d7520;
    b.adj = adj;
    b.zero = 0;

    fn_005da8b0(g_0097a26c, adj, "Jump", "Control", b, a, 4);
    atexit(fn_007ff3c0);
}

extern "C" void* fn_006a0920(unsigned int size);

struct Local_005d81d0_Base {};
struct Local_005d81d0_Obj : virtual public Local_005d81d0_Base {};

typedef int (Local_005d81d0_Obj::*Local_005d81d0_GetFn)() const;
typedef void (Local_005d81d0_Obj::*Local_005d81d0_SetFn)(int);

struct Local_005d81d0_GetSet {
    virtual bool isReadOnly() const = 0;
    virtual bool isWriteOnly() const = 0;
    virtual int getValue(const void*) const = 0;
    virtual void setValue(void*, const int&) const = 0;
};

struct Local_005d81d0_GetSetImpl : public Local_005d81d0_GetSet {
    Local_005d81d0_GetFn get;
    Local_005d81d0_SetFn set;

    Local_005d81d0_GetSetImpl(Local_005d81d0_GetFn g, Local_005d81d0_SetFn s)
        : Local_005d81d0_GetSet(), get(g), set(s) {}

    static void* operator new(unsigned int sz) { return fn_006a0920(sz); }
    static void operator delete(void*) {}

    virtual bool isReadOnly() const { return false; }
    virtual bool isWriteOnly() const { return false; }
    virtual int getValue(const void* o) const { return (((const Local_005d81d0_Obj*)o)->*get)(); }
    virtual void setValue(void* o, const int& v) const { (((Local_005d81d0_Obj*)o)->*set)(v); }
};

struct Local_005d81d0_AutoPtr {
    Local_005d81d0_GetSet* _Myptr;
    Local_005d81d0_AutoPtr* set(Local_005d81d0_GetSet* p) { _Myptr = p; return this; }
};

extern "C" Local_005d81d0_AutoPtr* fn_005d81d0(Local_005d81d0_AutoPtr* __restrict out, Local_005d81d0_GetFn get, Local_005d81d0_SetFn set)
{
    int volatile dummy = 0;
    return out->set(new Local_005d81d0_GetSetImpl(get, set));
}

#include <vector>

namespace Ogre
{
    class Light;

    class Node
    {
    public:
        virtual const std::vector<Light*>& getLights() const;
    };

    // INFERRED: This is a thunk/import that jumps to the actual implementation
    // The disassembly shows jmp dword ptr [0x80414c] which is an import table entry
    extern "C" const std::vector<Light*>& (__thiscall *g_0080414c)(const Node*);

    const std::vector<Light*>& Node::getLights() const
    {
        // INFERRED: Call through the import table pointer
        return g_0080414c(this);
    }
}
