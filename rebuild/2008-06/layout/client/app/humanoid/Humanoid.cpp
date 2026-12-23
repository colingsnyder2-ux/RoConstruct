// =============================================================================
// Humanoid.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/humanoid/Humanoid.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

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
#include "v8kernel/Kernel.h"
#include "v8datamodel/Teams.h"          // native (read only): getTeamColorForHumanoid 005d6180
#include "util/Color.h"                 // Color::lightGreen 005d7560
#include "RbxGraphics/Adorn.h"
#include "humanoid/HumanoidState.h"
#include <stdlib.h>
#include <vector>
#include "reflection/property.h"
#include "v8datamodel/JointInstance.h"
#include "util/Name.h"
#include <string>
#include "set"
#include "util/Rect.h"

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

	extern Reflection::PropDescriptor<Humanoid, G3D::Vector3> propWalkToPoint; // 0097a4cc
	extern Reflection::PropDescriptor<Humanoid, G3D::Vector3> propWalkDirection; // 0097a4e8
	extern Reflection::PropDescriptor<Humanoid, float> propWalkRotationalVelocity; // 0097a2d8
	extern Reflection::PropDescriptor<Humanoid, bool> propJump;                       // 0097a26c
	extern Reflection::PropDescriptor<Humanoid, G3D::Vector3> propTargetPoint; // 0097a4b0
	extern Reflection::PropDescriptor<Humanoid, bool> propSit;                           // 0097a3ec
	extern Reflection::PropDescriptor<Humanoid, bool> propStrafe;               // 0097a5c0
	extern Reflection::PropDescriptor<Humanoid, float> propHealth;   // defined in Humanoid2008
	extern Reflection::PropDescriptor<Humanoid, float> propMaxHealth;   // defined in Humanoid2008

	static Reflection::BoundFuncDesc<Humanoid, void(float), 1> func_TakeDamage(
		&Humanoid::takeDamage,
		"TakeDamage",
		"amount",
		Reflection::FunctionDescriptor::NeedTrustedCaller); // 0097a288
	extern Reflection::BoundFuncDesc<Humanoid, void(G3D::Vector3, boost::shared_ptr<Instance>), 2> func_MoveTo; // 0097a408

	Humanoid::Humanoid()
		: health(100.0f),
		maxHealth(100.0f),
		walkMode(DIRECTION_MOVE),
		walkTimer(0),
		walkRotationalVelocity(0.0f),
		jump(false),
		imDead(false),
		hadHeadJoint(false),
		sit(false),
		strafe(false),
		world(NULL)
	{
		setName("Humanoid");
	}

	Humanoid::~Humanoid()
	{
	}

	bool Humanoid::askSetParent(const Instance* instance) const
	{
		return dynamic_cast<const ModelInstance*>(instance) != NULL;
	}

	ModelInstance* Humanoid::getCharacterFromHumanoid(Humanoid* humanoid)
	{
		if (humanoid)
		{
			if (ModelInstance* character = dynamic_cast<ModelInstance*>(humanoid->getParent()))
				return character;
		}

		return NULL;
	}

	PartInstance* Humanoid::getTorsoSlow() const
	{
		return dynamic_cast<PartInstance*>(getParent()->findFirstChildByName("Torso"));
	}

	Humanoid* Humanoid::modelIsCharacter(const Instance* testModel)
	{
		if (testModel)
		{
			if (const ModelInstance* model = dynamic_cast<const ModelInstance*>(testModel))
				return model->findModifierOfType<Humanoid>();
		}

		return NULL;
	}

	Humanoid* Humanoid::getLocalHumanoidFromContext(const Instance* context)
	{
		return modelIsCharacter(Network::Players::findLocalCharacter(context));
	}

	void Humanoid::onAncestorChanged(const AncestorChanged& event)
	{
		Instance::onAncestorChanged(event);
		World* worldInWorkspace = Workspace::getWorldIfInWorkspace(this);
		if (worldInWorkspace != world)
		{
			if (world)
				world->getKernel().removeConnector2ndPass(this);
			world = worldInWorkspace;
			if (world)
			{
				currentState.reset(HUMAN::HumanoidState::createDefault(this));
				world->getKernel().insertConnector2ndPass(this);
				onLocalHumanoidEnteringWorkspace();
			}
		}
	}

	void Humanoid::onLocalHumanoidEnteringWorkspace()
	{
		Workspace* workspace = ServiceProvider::find<Workspace>(this);
		if (this == modelIsCharacter(Network::Players::findLocalCharacter(this)))
		{
			if (workspace->getCamera()->getCameraType() == Camera::CUSTOM_CAMERA && workspace->getCamera()->getCameraSubject() != this)
				workspace->getCamera()->setCameraSubject(this);
		}
	}

	void Humanoid::render2d(Adorn* adorn)
	{
		if (this != modelIsCharacter(Network::Players::findLocalCharacter(this)))
		{
			Workspace* workspace = Workspace::findWorkspace(this);
			if (workspace)
				renderMultiplayer(adorn, workspace->getGCamera());
		}
	}

	G3D::CoordinateFrame Humanoid::getTopOfHead() const
	{
		return G3D::CoordinateFrame(G3D::Vector3(0.0f, 0.5f, 0.0f));
	}

	G3D::CoordinateFrame Humanoid::getRightArmGrip() const
	{
		G3D::CoordinateFrame cframe;
		cframe.lookAt(G3D::Vector3(0.0f, -1.0f, 0.0f), G3D::Vector3(0.0f, 0.0f, -1.0f));
		cframe.translation = G3D::Vector3(0.0f, -1.0f, 0.0f);

		return cframe;
	}

	PartInstance* Humanoid::findRightArm() const
	{
		return static_cast<PartInstance*>(getParent() ? getParent()->findFirstChildByName("Right Arm") : NULL);
	}

	void Humanoid::renderWaypoint(Adorn* adorn, const G3D::Vector3& waypoint)
	{
		DrawAdorn::cylinder(adorn, G3D::CoordinateFrame(waypoint), 1, 0.2f, 1.0f, G3D::Color3::green());
	}

	void Humanoid::computeForce(const float dt, bool throttling)
	{
		if (world)
			currentState->onComputeForce(dt);
	}

	inline G3D::Vector3 Humanoid::getIntendedMovementVector()
	{
		return getIntendedMovementVector(false);
	}

	G3D::Vector3 Humanoid::updateWalkDirection()
	{
		return getIntendedMovementVector(true);
	}

	float Humanoid::getIntendedRotationAboutYAxis()
	{
		return currentState.get() ? currentState->getIntendedRotationAboutYAxis() : 0.0f;
	}

	void Humanoid::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (oldProvider)
		{
			currentState.reset();
			Listener<RunService, Stepped>* listener = this;
			if (RunService* runService = oldProvider->create<RunService>())
				runService->Notifier<RunService, Stepped>::removeListener(listener);
		}

		if (newProvider)
		{
			Listener<RunService, Stepped>* listener = this;
			if (RunService* runService = newProvider->create<RunService>())
				runService->Notifier<RunService, Stepped>::addListener(listener);
		}
	}

	void Humanoid::setHealth(float value)
	{
		float clamped = G3D::clamp(value, 0.0f, maxHealth);
		if (health != clamped)
		{
			health = clamped;
			raisePropertyChanged(propHealth);
			if (health == 0.0f && !imDead)
			{
				imDead = true;
				event_Died.fire(this);
			}
		}
	}

	void Humanoid::setMaxHealth(float value)
	{
		if (maxHealth != value)
		{
			maxHealth = value;
			raisePropertyChanged(propMaxHealth);
		}
	}

	void Humanoid::setWalkDirection(const G3D::Vector3& value)
	{
		if (walkDirection != value)
		{
			if (value == G3D::Vector3::zero())
			{
				walkDirection = value;
			}
			else
			{
				walkDirection = G3D::Vector3(value.x, 0.0f, value.z).direction();
				walkMode = DIRECTION_MOVE;
			}

			raisePropertyChanged(propWalkDirection);
		}
	}

	void Humanoid::setWalkToPoint(const G3D::Vector3& value)
	{
		if (walkToPoint != value)
		{
			walkToPoint = value;
			raisePropertyChanged(propWalkToPoint);
		}

		walkMode = (walkMode == HAS_PART) ? CLICK_TO_MOVE : HAS_POINT;
		walkTimer = (walkMode == CLICK_TO_MOVE) ? 240 : 0;
	}

	void Humanoid::setStrafe(bool value)
	{
		if (strafe != value)
		{
			strafe = value;
			raisePropertyChanged(propStrafe);
		}
	}

	void Humanoid::setJump(bool value)
	{
		if (jump != value)
		{
			jump = value;
			raisePropertyChanged(propJump);
		}
	}

	void Humanoid::setSit(bool value)
	{
		if (sit != value)
		{
			sit = value;
			raisePropertyChanged(propSit);
		}
	}

	// removed: event_Died is initialized by its gated unit.
	// removed: event_Running is initialized by its gated unit.
	// removed: event_Climbing is initialized by its gated unit.
	// removed: event_Jumping is initialized by its gated unit.
	// removed: event_FreeFalling is initialized by its gated unit.
	// removed: event_GettingUp is initialized by its gated unit.
	// removed: event_Strafing is initialized by its gated unit.
	// removed: event_FallingDown is initialized by its gated unit.
	// removed: event_Seated is initialized by its gated unit.
}

#define NATIVE_HUMANOID2008_DONOR_CONNECTOR

namespace RBX
{
	namespace HUMAN
	{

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
				case 16: return hasCharacterPart();
				default: return false;
			}
		}

	}
}

// INFERRED: source/target RTTI types are unknown; polymorphic stand-ins are used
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

extern "C" int __fastcall fn_005da7e0(
	void* self,
	int unusedEdx,
	const char* name,
	const char* category,
	MemberPtr12 a,
	MemberPtr12 b,
	int flags);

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

	static void* operator new(unsigned int sz) { return ::operator new(sz); }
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

	// removed: Node::getLights comes from the rgmain.dll import.
}

namespace RBX
{
	namespace Reflection
	{
		void RefPropertyDescriptor::setVariant(RBX::Reflection::DescribedBase* instance, const RBX::Reflection::Value& value) const
		{
			boost::shared_ptr<RBX::Reflection::DescribedBase> ref = value.get<boost::shared_ptr<RBX::Reflection::DescribedBase> >();
			setRefValue(instance, ref.get());
		}
	}
}

// INFERRED: 0x0069fd0e is a linker import thunk (jmp [IAT]) into rgmain.dll, not compiled code.
// INFERRED: no class header was provided, so this declares a minimal Ogre::Renderable.
namespace Ogre
{
	class Renderable;
}

// INFERRED: stands in for the rgmain.dll export. A one-argument __fastcall passes `this` in ecx, as __thiscall does.
extern "C" __declspec(dllimport) unsigned short __fastcall rgmain_getNumWorldTransforms(const Ogre::Renderable* self);

namespace Ogre
{
	class Renderable
	{
	public:
		virtual unsigned short getNumWorldTransforms(void) const;
	};

	// removed: Renderable::getNumWorldTransforms comes from the rgmain.dll import.
}

// ---- merged from HumanoidExtraA.cpp ----
// INFERRED: The supplied verified analog is empty. This destructor body follows
// the native class layout, but its byte-exact code generation is unverified.

extern "C" void __fastcall fn_005d7d20(RBX::Humanoid* self, int unusedEdx)
{
	self->RBX::Humanoid::~Humanoid();
}

namespace RBX
{

	inline RBX::Primitive* Humanoid::getTorsoPrimitive() const
	{
		PartInstance* part = getTorso();
		return part ? part->getPrimitive() : 0;
	}

}

// INFERRED: owner class is unknown; only the Instance* at offset 0x104 matters.
struct Fn5d7a90Owner {
	char pad[0x104];
	RBX::Instance* instance;
};

extern "C" RBX::Instance* __fastcall fn_005d7a90(Fn5d7a90Owner* self, int unusedEdx)
{
	// INFERRED: the original loads the pointer into a register for the null test and
	// reloads it from the member after the string temporary is built. A local copy used
	// only for the test reproduces that load pattern.
	RBX::Instance* p = self->instance;
	return p
		? self->instance->findFirstChildByName(std::string("Right Arm"))
		: 0;
}

// ---- merged from Humanoid_getIntendedMovementVector.cpp ----
namespace RBX
{
	G3D::Vector3 Humanoid::getIntendedMovementVector(bool setWalkMode)
	{
		G3D::Vector3 result = G3D::Vector3::zero();

		if (walkMode == DIRECTION_MOVE)
		{
			result = walkDirection;
		}
		else if (walkMode == CLICK_TO_MOVE)
		{
			PartInstance* torso = getTorso();
			G3D::Vector3 worldPosition;

			if (torso && hasWalkToPoint(worldPosition))
			{
				G3D::Vector3 delta = worldPosition - torso->getCoordinateFrame().translation;
				worldPosition.x = delta.x;
				worldPosition.y = delta.y + 3.0f;
				worldPosition.z = delta.z;
				float distance = (worldPosition.z * worldPosition.z + worldPosition.x * worldPosition.x) + worldPosition.y * worldPosition.y;
				worldPosition.y = 0.0f;  // 005d9a50 exact: target stores y=0 before the single sqrtf compare
				if (sqrtf(distance) < 2.0f)
				{
					if (setWalkMode)
						walkMode = DIRECTION_MOVE;

					result = G3D::Vector3::zero();
				}
				else
				{
					result = worldPosition.unit();
				}
			}
		}

		return result;
	}

}

namespace RBX
{
	// 005d7990: Network::Players::findLocalCharacter 0049aca0 (cdecl, context), then a tail jump to
	// getHeadFromCharacter 005d75a0 with the result. Callers: MouseCommand::distanceFromCharacter 00615830 /
	// characterCanReach 00615880, ShootTool::shoot 0063e890, LaserTool::onMouseDown 0063f970.
	PartInstance* Humanoid::getLocalHeadFromContext(const Instance* context)
	{
		return getHeadFromCharacter(Network::Players::findLocalCharacter(context));
	}
}

// 00644420

template std::set<RBX::Primitive*, std::less<RBX::Primitive*>, std::allocator<RBX::Primitive*> >::set(
    std::vector<RBX::Primitive*>::iterator,
    std::vector<RBX::Primitive*>::iterator);

namespace RBX
{

	// Template members the shared headers only declare (same definitions as Seat.cpp / NetworkPlayer.cpp).

	namespace Reflection
	{
		// Declared (not defined) in reflection/reflection.h (same definition as NetworkPlayers.cpp).
	}

	Reflection::PropDescriptor<Humanoid, G3D::Vector3> propWalkToPoint(
		"WalkToPoint",
		"Control",
		&Humanoid::getWalkToPoint,
		&Humanoid::setWalkToPoint,
		Reflection::PropertyDescriptor::STREAMING); // 0097a4cc
	Reflection::PropDescriptor<Humanoid, G3D::Vector3> propWalkDirection(
		"WalkDirection",
		"Control",
		&Humanoid::getWalkDirection,
		&Humanoid::setWalkDirection,
		Reflection::PropertyDescriptor::STREAMING); // 0097a4e8
	Reflection::PropDescriptor<Humanoid, float> propWalkRotationalVelocity(
		"WalkRotationalVelocity",
		"Control",
		&Humanoid::getWalkRotationalVelocity,
		&Humanoid::setWalkRotationalVelocity,
		Reflection::PropertyDescriptor::STREAMING); // 0097a2d8
	Reflection::PropDescriptor<Humanoid, bool> propJump("Jump", "Control", &Humanoid::getJump, &Humanoid::setJump, Reflection::PropertyDescriptor::STREAMING);                       // 0097a26c
	Reflection::PropDescriptor<Humanoid, G3D::Vector3> propTargetPoint(
		"TargetPoint",
		"Control",
		&Humanoid::getTargetPoint,
		&Humanoid::setTargetPoint,
		Reflection::PropertyDescriptor::STREAMING); // 0097a4b0
	Reflection::PropDescriptor<Humanoid, bool> propSit("Sit", "Control", &Humanoid::getSit, &Humanoid::setSit, Reflection::PropertyDescriptor::STREAMING);                           // 0097a3ec
	Reflection::PropDescriptor<Humanoid, bool> propStrafe("Strafe", "Control", &Humanoid::getStrafe, &Humanoid::setStrafe, Reflection::PropertyDescriptor::STREAMING);               // 0097a5c0
	Reflection::PropDescriptor<Humanoid, float> propHealth("Health", "Game", &Humanoid::getHealth, &Humanoid::setHealth, Reflection::PropertyDescriptor::STANDARD);                    // 0097a460
	Reflection::PropDescriptor<Humanoid, float> propMaxHealth("MaxHealth", "Game", &Humanoid::getMaxHealth, &Humanoid::setMaxHealth, Reflection::PropertyDescriptor::STANDARD);       // 0097a3d0

	Reflection::BoundFuncDesc<Humanoid, void(G3D::Vector3, boost::shared_ptr<Instance>), 2> func_MoveTo(
		&Humanoid::moveTo2,
		"MoveTo",
		"location",
		"part",
		Reflection::FunctionDescriptor::NeedTrustedCaller); // 0097a408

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

// ---- merged from Humanoid_renderMultiplayer.cpp ----
namespace RBX
{
	void Humanoid::renderMultiplayer(Adorn* adorn, const G3D::GCamera& camera)
	{
		PartInstance* head = getHead();
		if (head)
		{
			G3D::Vector3 headPosition = head->getCoordinateFrame().translation;
			headPosition.y += 1.5f;
			G3D::Vector3 screen = camera.project(headPosition, adorn->getViewport());
			float distance = (camera.getCoordinateFrame().translation - headPosition).magnitude();

			if (distance < 100.0f && head->getTransparencyXml() < 0.99f)
			{
				int fontSize = 8;
				if (distance < 20.0f)
					fontSize = 12;
				else if (distance < 50.0f)
					fontSize = 10;

				Teams* teams = ServiceProvider::find<Teams>(this);
				G3D::Color3 color = teams ? teams->getTeamColorForHumanoid(this) : G3D::Color3::white();

				adorn->drawFont2D(getParent()->getName(), screen.xy(), fontSize, G3D::Color4(color, 1.0f),
								  G3D::Color4(G3D::Color3::black(), 1.0f), Adorn::XALIGN_CENTER, Adorn::YALIGN_BOTTOM,
								  Adorn::PROPORTIONAL_SPACING);

				float width = (float)(fontSize * 4);
				G3D::Vector2 low(screen.x - 0.5f * width, screen.y);
				G3D::Vector2 high = low + G3D::Vector2(width, (float)(fontSize / 2));
				float healthX = low.x + relativeHealth() * width;

				Rect greenBarRect(low, G3D::Vector2(healthX, high.y));
				Rect redBarRect(G3D::Vector2(healthX, low.y), high);

				adorn->rect2d(greenBarRect.toRect2D(), Color::lightGreen());
				adorn->rect2d(redBarRect.toRect2D(), G3D::Color3::red());
			}
		}
	}
}
