// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "humanoid/Humanoid2008.h"
#include "AppDraw/DrawAdorn.h"
#include "Network/Players.h" // findLocalCharacter 0049aca0 (getLocalHumanoidFromContext 005d9bb0)
#include "v8datamodel/PartInstance.h" // getIntendedMovementVector(bool) 005d9a50: getCoordinateFrame 00598cb0
#include "v8datamodel/Workspace.h"    // native (read only): getWorldIfInWorkspace 005a3390, findWorkspace 005a3380
#include "v8datamodel/Teams.h" // native (read only): getTeamColorForHumanoid 005d6180
#include "util/Color.h"        // Color::lightGreen 005d7560
#include "util/Rect.h"
#include "reflection/reflection.inl"
#include "util/Object.h"
#include "v8datamodel/ModelInstance.h"
#include <vector>
#include "v8datamodel/ForceField.h"
#include "v8datamodel/JointInstance.h"
#include "humanoid/HumanoidStates1.h"

namespace RBX
{
	char sHumanoid[] = "Humanoid"; // 009537e8 (.data; doDeclare 0048a2c0, classDescriptor 005c0860)

	namespace Reflection
	{
		// Declared (not defined) in reflection/reflection.h (same definition as NetworkPlayers.cpp).
		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 2>::BoundFuncDesc(
		    typename BoundFuncDesc<Class, Function, 2>::FunctionSig function, const char* name, const char* arg1Name,
		    const char* arg2Name, Security security)
		    : FuncDesc<Class>(name, security),
		      function(function),
		      default1(),
		      default2()
		{
			declareSignature(arg1Name, arg2Name);
		}
	}

	extern Reflection::PropDescriptor<Humanoid, G3D::Vector3> propWalkToPoint;     // 0097a4cc
	extern Reflection::PropDescriptor<Humanoid, G3D::Vector3> propWalkDirection;   // 0097a4e8
	extern Reflection::PropDescriptor<Humanoid, float> propWalkRotationalVelocity; // 0097a2d8
	extern Reflection::PropDescriptor<Humanoid, bool> propJump;                    // 0097a26c
	extern Reflection::PropDescriptor<Humanoid, G3D::Vector3> propTargetPoint;     // 0097a4b0
	extern Reflection::PropDescriptor<Humanoid, bool> propSit;                     // 0097a3ec
	extern Reflection::PropDescriptor<Humanoid, bool> propStrafe;                  // 0097a5c0
	extern Reflection::PropDescriptor<Humanoid, float> propHealth;                 // defined in Humanoid2008
	extern Reflection::PropDescriptor<Humanoid, float> propMaxHealth;              // defined in Humanoid2008

	static Reflection::BoundFuncDesc<Humanoid, void(float), 1> func_TakeDamage(&Humanoid::takeDamage, "TakeDamage",
	    "amount",
	    Reflection::FunctionDescriptor::NeedTrustedCaller); // 0097a288
	extern Reflection::BoundFuncDesc<Humanoid, void(G3D::Vector3, boost::shared_ptr<Instance>), 2>
	    func_MoveTo; // 0097a408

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

	Humanoid::~Humanoid() {}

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
			if (workspace->getCamera()->getCameraType() == Camera::CUSTOM_CAMERA &&
			    workspace->getCamera()->getCameraSubject() != this)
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
			case 0:
				return humanoid->imDead;
			case 1:
				return humanoid->getJump();
			case 4:
				return humanoid->getSit();
			case 5:
				return !humanoid->getSit();
			case 6:
				return tipped();
			case 7:
				return upright();
			case 8:
				return floorFound;
			case 9:
				return !floorFound;
			case 2:
				return humanoid->getStrafe();
			case 3:
				return !humanoid->getStrafe();
			case 11:
				return floorPart.get() != NULL;
			case 10:
				return floorPart.get() == NULL;
			case 12:
				return onFloorStep();
			case 13:
				return !onFloorStep();
			case 15:
				return value0c <= 0.0f;
			case 14:
				return flag11;
			case 16:
				return hasCharacterPart();
			default:
				return false;
			}
		}

	}
}

// INFERRED: source/target RTTI types are unknown; polymorphic stand-ins are used
struct FnBase005d9db0
{
	virtual ~FnBase005d9db0();
};

struct FnDerived005d9db0 : public FnBase005d9db0
{
};

// INFERRED: owner object with a polymorphic pointer at +0x104
struct FnSelf005d9db0
{
	char pad[0x104];
	FnBase005d9db0* obj;
};

// INFERRED: 8-byte bound callback passed by value (matches boost::bind(&collectAllDescendantCharacterPrims, _1, boost::ref(primitives))).
struct Local_005d9db0_Bind
{
	void (*fn)();
	int arg;
};

extern "C" int __fastcall fn_005d8540(void* self, Local_005d9db0_Bind cb);
extern "C" void fn_005d9d10();

extern "C" void __fastcall fn_005d9db0(FnSelf005d9db0* self, int unusedEdx, int arg)
{
	if (self)
	{
		FnDerived005d9db0* d = dynamic_cast<FnDerived005d9db0*>(self->obj);
		if (d)
		{
			Local_005d9db0_Bind cb = {&fn_005d9d10, arg};
			fn_005d8540(d, cb);
		}
	}
}

// INFERRED: Three-word values represent member-function pointers.
struct MemberPointer
{
	void (*function)();
	int adjustment;
	int virtualOffset;
};

extern "C" void fn_005dc0c0();
extern "C" void fn_005d7510();
extern "C" void __cdecl fn_007ff420();
extern "C" char g_0097a4cc;

extern "C" void __fastcall fn_005da640(void* self, int unusedEdx, const char* name, const char* category,
    MemberPointer first, MemberPointer second, int flags);

extern "C" void __cdecl fn_007f6450()
{
	// INFERRED: Member-pointer roles and object type are unknown.
	MemberPointer second = {fn_005dc0c0, -332, 0};
	MemberPointer first = {fn_005d7510, -332, 0};

	fn_005da640(&g_0097a4cc, -332, "WalkToPoint", "Control", first, second, 4);
	atexit(fn_007ff420);
}

// INFERRED: Three-word values represent member function pointers.
struct MemberFunction
{
	void(__cdecl* function)();
	int adjustment;
	int virtualBase;
};

extern "C" char g_0097a4e8;
extern "C" void __cdecl fn_005d74d0();
extern "C" void __cdecl fn_005dbf80();
extern "C" void __cdecl fn_007ff400();

extern "C" int __fastcall fn_005da710(void* self, int unusedEdx, const char* name, const char* category,
    MemberFunction getter, MemberFunction setter, int flags);

extern "C" void __cdecl fn_007f64b0()
{
	MemberFunction getter = {fn_005d74d0, -332, 0};
	MemberFunction setter = {fn_005dbf80, -332, 0};
	fn_005da710(&g_0097a4e8, -332, "WalkDirection", "Control", setter, getter, 4);
	atexit(fn_007ff400);
}

// INFERRED: 12-byte by-value accessor, shaped like an MSVC member-function pointer
// for a class with virtual inheritance: {address, this-adjust, vbtable offset}.
struct MemberPtr12
{
	void* fn;
	int adj;
	int vb;
};

extern "C" int __fastcall fn_005da7e0(
    void* self, int unusedEdx, const char* name, const char* category, MemberPtr12 a, MemberPtr12 b, int flags);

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
	atexit((void(__cdecl*)())fn_007ff3e0);
}

// INFERRED: 12-byte by-value descriptor (function pointer, this-adjust, zero), passed on the stack
struct Local_007f6570
{
	void* fn;
	int adj;
	int zero;
};

extern "C" void fn_005dc270();
extern "C" void fn_005d7520();
extern "C" void fn_007ff3c0();
extern "C" char g_0097a26c[];

// INFERRED: the 9 stack arguments are two strings, two 12-byte structs and the int 4
extern "C" int __fastcall fn_005da8b0(
    void* self, int unusedEdx, const char* name, const char* group, Local_007f6570 b, Local_007f6570 a, int flags);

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

struct Local_005d81d0_Base
{
};

struct Local_005d81d0_Obj : virtual public Local_005d81d0_Base
{
};

typedef int (Local_005d81d0_Obj::*Local_005d81d0_GetFn)() const;
typedef void (Local_005d81d0_Obj::*Local_005d81d0_SetFn)(int);

struct Local_005d81d0_GetSet
{
	virtual bool isReadOnly() const = 0;
	virtual bool isWriteOnly() const = 0;
	virtual int getValue(const void*) const = 0;
	virtual void setValue(void*, const int&) const = 0;
};

struct Local_005d81d0_GetSetImpl : public Local_005d81d0_GetSet
{
	Local_005d81d0_GetFn get;
	Local_005d81d0_SetFn set;

	Local_005d81d0_GetSetImpl(Local_005d81d0_GetFn g, Local_005d81d0_SetFn s) : Local_005d81d0_GetSet(), get(g), set(s)
	{
	}

	static void* operator new(unsigned int sz) { return ::operator new(sz); }

	static void operator delete(void*) {}

	virtual bool isReadOnly() const { return false; }

	virtual bool isWriteOnly() const { return false; }

	virtual int getValue(const void* o) const { return (((const Local_005d81d0_Obj*)o)->*get)(); }

	virtual void setValue(void* o, const int& v) const { (((Local_005d81d0_Obj*)o)->*set)(v); }
};

struct Local_005d81d0_AutoPtr
{
	Local_005d81d0_GetSet* _Myptr;

	Local_005d81d0_AutoPtr* set(Local_005d81d0_GetSet* p)
	{
		_Myptr = p;
		return this;
	}
};

extern "C" Local_005d81d0_AutoPtr* fn_005d81d0(
    Local_005d81d0_AutoPtr* __restrict out, Local_005d81d0_GetFn get, Local_005d81d0_SetFn set)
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
	extern "C" const std::vector<Light*>&(__thiscall* g_0080414c)(const Node*);

	// removed: Node::getLights comes from the rgmain.dll import.
}

namespace RBX
{
	namespace Reflection
	{
		void RefPropertyDescriptor::setVariant(
		    RBX::Reflection::DescribedBase* instance, const RBX::Reflection::Value& value) const
		{
			boost::shared_ptr<RBX::Reflection::DescribedBase> ref =
			    value.get<boost::shared_ptr<RBX::Reflection::DescribedBase> >();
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
struct Fn5d7a90Owner
{
	char pad[0x104];
	RBX::Instance* instance;
};

extern "C" RBX::Instance* __fastcall fn_005d7a90(Fn5d7a90Owner* self, int unusedEdx)
{
	// INFERRED: the original loads the pointer into a register for the null test and
	// reloads it from the member after the string temporary is built. A local copy used
	// only for the test reproduces that load pattern.
	RBX::Instance* p = self->instance;
	return p ? self->instance->findFirstChildByName(std::string("Right Arm")) : 0;
}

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
				float distance = (worldPosition.z * worldPosition.z + worldPosition.x * worldPosition.x) +
				                 worldPosition.y * worldPosition.y;
				worldPosition.y = 0.0f; // 005d9a50 exact: target stores y=0 before the single sqrtf compare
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

	// 005d7990
	PartInstance* Humanoid::getLocalHeadFromContext(const Instance* context)
	{
		return getHeadFromCharacter(Network::Players::findLocalCharacter(context));
	}
}

// 00644420

template std::set<RBX::Primitive*, std::less<RBX::Primitive*>, std::allocator<RBX::Primitive*> >::set(
    std::vector<RBX::Primitive*>::iterator, std::vector<RBX::Primitive*>::iterator);

namespace RBX
{
	// Template members the shared headers only declare (same definitions as Seat.cpp / NetworkPlayer.cpp).

	namespace Reflection
	{
		// Declared (not defined) in reflection/reflection.h (same definition as NetworkPlayers.cpp).
	}

	Reflection::PropDescriptor<Humanoid, G3D::Vector3> propWalkToPoint("WalkToPoint", "Control",
	    &Humanoid::getWalkToPoint, &Humanoid::setWalkToPoint,
	    Reflection::PropertyDescriptor::STREAMING); // 0097a4cc
	Reflection::PropDescriptor<Humanoid, G3D::Vector3> propWalkDirection("WalkDirection", "Control",
	    &Humanoid::getWalkDirection, &Humanoid::setWalkDirection,
	    Reflection::PropertyDescriptor::STREAMING); // 0097a4e8
	Reflection::PropDescriptor<Humanoid, float> propWalkRotationalVelocity("WalkRotationalVelocity", "Control",
	    &Humanoid::getWalkRotationalVelocity, &Humanoid::setWalkRotationalVelocity,
	    Reflection::PropertyDescriptor::STREAMING); // 0097a2d8
	Reflection::PropDescriptor<Humanoid, bool> propJump("Jump", "Control", &Humanoid::getJump, &Humanoid::setJump,
	    Reflection::PropertyDescriptor::STREAMING); // 0097a26c
	Reflection::PropDescriptor<Humanoid, G3D::Vector3> propTargetPoint("TargetPoint", "Control",
	    &Humanoid::getTargetPoint, &Humanoid::setTargetPoint,
	    Reflection::PropertyDescriptor::STREAMING); // 0097a4b0
	Reflection::PropDescriptor<Humanoid, bool> propSit(
	    "Sit", "Control", &Humanoid::getSit, &Humanoid::setSit, Reflection::PropertyDescriptor::STREAMING); // 0097a3ec
	Reflection::PropDescriptor<Humanoid, bool> propStrafe("Strafe", "Control", &Humanoid::getStrafe,
	    &Humanoid::setStrafe, Reflection::PropertyDescriptor::STREAMING); // 0097a5c0
	Reflection::PropDescriptor<Humanoid, float> propHealth("Health", "Game", &Humanoid::getHealth, &Humanoid::setHealth,
	    Reflection::PropertyDescriptor::STANDARD); // 0097a460
	Reflection::PropDescriptor<Humanoid, float> propMaxHealth("MaxHealth", "Game", &Humanoid::getMaxHealth,
	    &Humanoid::setMaxHealth, Reflection::PropertyDescriptor::STANDARD); // 0097a3d0

	Reflection::BoundFuncDesc<Humanoid, void(G3D::Vector3, boost::shared_ptr<Instance>), 2> func_MoveTo(
	    &Humanoid::moveTo2, "MoveTo", "location", "part",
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

	namespace HUMAN
	{
		const int HumanoidState::transitionTable[][18] = {
		    {11, 13, 13, 13, 10, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 1, 13, 1},
		    {11, 13, 13, 13, 10, 13, 13, 6, 13, 13, 13, 13, 13, 13, 13, 13, 13, 2},
		    {11, 13, 13, 13, 10, 13, 0, 13, 13, 13, 3, 13, 13, 13, 3, 3, 13, 3},
		    {11, 13, 13, 13, 10, 13, 0, 13, 13, 13, 13, 5, 13, 13, 13, 13, 13, 4},
		    {11, 13, 13, 13, 10, 13, 0, 13, 9, 13, 13, 6, 13, 13, 13, 13, 13, 5},
		    {11, 13, 13, 13, 10, 13, 0, 13, 9, 13, 3, 13, 13, 13, 13, 6, 13, 6},
		    {11, 2, 13, 13, 10, 13, 0, 13, 9, 13, 3, 13, 13, 13, 13, 7, 13, 7},
		    {11, 2, 8, 13, 10, 13, 13, 13, 9, 13, 3, 13, 6, 13, 13, 13, 6, 8},
		    {11, 2, 13, 6, 10, 13, 13, 13, 9, 13, 3, 13, 6, 13, 13, 13, 6, 9},
		    {11, 2, 13, 13, 10, 13, 0, 13, 13, 6, 9, 9, 13, 13, 13, 13, 13, 10},
		    {11, 2, 13, 13, 13, 6, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 11}};
	}
}

template G3D::Vector3 RBX::Reflection::PropDescriptor<RBX::Humanoid,
    G3D::Vector3>::GetSetImpl<G3D::Vector3 const& (RBX::Humanoid::*)(void) const,
    void (RBX::Humanoid::*)(G3D::Vector3 const&)>::getValue(RBX::Reflection::DescribedBase const*) const;

namespace RBX
{
	namespace Reflection
	{
	}

	float (Humanoid::* const forceGetMaxHealth)() const = &Humanoid::getMaxHealth;

	Reflection::PropDescriptor<Humanoid, float>* forcePropDescriptorCtor()
	{
		return new Reflection::PropDescriptor<Humanoid, float>("MaxHealth", "Game", &Humanoid::getMaxHealth,
		    &Humanoid::setMaxHealth, Reflection::PropertyDescriptor::STANDARD);
	}

	Reflection::PropDescriptor<Humanoid, G3D::Vector3>* forcePropVector3RefCtor()
	{
		return new Reflection::PropDescriptor<Humanoid, G3D::Vector3>("WalkToPoint", "Control",
		    &Humanoid::getWalkToPoint, &Humanoid::setWalkToPoint, Reflection::PropertyDescriptor::STREAMING);
	}

	Reflection::PropDescriptor<Humanoid, G3D::Vector3>* forcePropVector3ValueCtor()
	{
		return new Reflection::PropDescriptor<Humanoid, G3D::Vector3>("WalkDirection", "Control",
		    &Humanoid::getWalkDirection, &Humanoid::setWalkDirection, Reflection::PropertyDescriptor::STREAMING);
	}

	Reflection::PropDescriptor<Humanoid, bool>* forcePropBoolCtor()
	{
		return new Reflection::PropDescriptor<Humanoid, bool>(
		    "Jump", "Control", &Humanoid::getJump, &Humanoid::setJump, Reflection::PropertyDescriptor::STREAMING);
	}
}

namespace
{
	struct AddPrimitive
	{
		std::vector<RBX::Primitive*>* out;

		void operator()(boost::shared_ptr<RBX::Instance> child) const
		{
			if (RBX::PartInstance* part = dynamic_cast<RBX::PartInstance*>(child.get()))
				out->push_back(part->getPrimitive());
		}
	};
}

namespace RBX
{
	void Humanoid::getPrimitives(std::vector<Primitive*>& primitives)
	{
		if (this)
			if (ModelInstance* model = dynamic_cast<ModelInstance*>(getParent()))
			{
				AddPrimitive visitor = {&primitives};
				model->visitChildren(visitor);
			}
	}
}

#define NATIVE_HUMANOID2008_DONOR_CONNECTOR

namespace RBX
{

	Reflection::RefPropDescriptor<Humanoid, PartInstance> propTorso(
	    "Torso", "Data", &Humanoid::getTorso, &Humanoid::setTorso, Reflection::PropertyDescriptor::UI); // 0097a538
	Reflection::RefPropDescriptor<Humanoid, PartInstance> propLeftLeg("LeftLeg", "Data", &Humanoid::getLeftLeg,
	    &Humanoid::setLeftLeg, Reflection::PropertyDescriptor::UI); // 0097a3b0
	Reflection::RefPropDescriptor<Humanoid, PartInstance> propRightLeg("RightLeg", "Data", &Humanoid::getRightLeg,
	    &Humanoid::setRightLeg, Reflection::PropertyDescriptor::UI); // 0097a5dc
	Reflection::RefPropDescriptor<Humanoid, PartInstance> propWalkToPart("WalkToPart", "Control",
	    &Humanoid::getWalkToPart, &Humanoid::setWalkToPart,
	    Reflection::PropertyDescriptor::STREAMING); // 0097a328

	PartInstance* Humanoid::getHead() const
	{
		if (!head && getParent())
			head = shared_from_dynamic_cast<PartInstance>(getParent()->findFirstChildByName("Head"));

		return head.get();
	}

	PartInstance* Humanoid::getTorso() const
	{
		if (!torso && getParent())
			torso = shared_from_dynamic_cast<PartInstance>(getParent()->findFirstChildByName("Torso"));

		return torso.get();
	}

	PartInstance* Humanoid::getLeftLeg() const
	{
		if (!leftLeg && getParent())
			leftLeg = shared_from_dynamic_cast<PartInstance>(getParent()->findFirstChildByName("Left Leg"));

		return leftLeg.get();
	}

	PartInstance* Humanoid::getRightLeg() const
	{
		if (!rightLeg && getParent())
			rightLeg = shared_from_dynamic_cast<PartInstance>(getParent()->findFirstChildByName("Right Leg"));

		return rightLeg.get();
	}

	PartInstance* Humanoid::getLeftArm() const
	{
		if (!leftArm && getParent())
			leftArm = shared_from_dynamic_cast<PartInstance>(getParent()->findFirstChildByName("Left Arm"));

		return leftArm.get();
	}

	PartInstance* Humanoid::getRightArm() const
	{
		if (!rightArm && getParent())
			rightArm = shared_from_dynamic_cast<PartInstance>(getParent()->findFirstChildByName("Right Arm"));

		return rightArm.get();
	}

	void Humanoid::takeDamage(float amount)
	{
		if (getTorso() && !ForceField::isProtected(getTorso()))
			setHealth(health - amount);
	}

	void Humanoid::setWalkToPart(PartInstance* value)
	{
		if (walkToPart.get() != value)
		{
			walkToPart = shared_from(value);
			raisePropertyChanged(propWalkToPart);
		}

		walkMode = (walkMode == HAS_POINT) ? CLICK_TO_MOVE : HAS_PART;
		walkTimer = (walkMode == CLICK_TO_MOVE) ? 240 : 0;
	}

	void Humanoid::setLeftLeg(PartInstance* value)
	{
		if (leftLeg.get() != value)
		{
			leftLeg = shared_from(value);
			raisePropertyChanged(propLeftLeg);
		}
	}

	void Humanoid::setRightLeg(PartInstance* value)
	{
		if (rightLeg.get() != value)
		{
			rightLeg = shared_from(value);
			raisePropertyChanged(propRightLeg);
		}
	}

	void Humanoid::setTorso(PartInstance* value)
	{
		if (torso.get() != value)
		{
			torso = shared_from(value);
			raisePropertyChanged(propTorso);
		}
	}

	ContactManager* Humanoid::getContactManager()
	{
		return world ? &world->getContactManager() : NULL;
	}

	void Humanoid::moveTo2(G3D::Vector3 worldPosition, boost::shared_ptr<Instance> part)
	{
		PartInstance* p = dynamic_cast<PartInstance*>(part.get());
		if (!p)
			throw std::runtime_error("Argument error: A Part is required");

		moveTo(worldPosition, p);
	}

	const G3D::CoordinateFrame Humanoid::getLocation() const
	{
		return getHead() ? getHead()->getCoordinateFrame() : G3D::CoordinateFrame();
	}

	void Humanoid::moveTo(const G3D::Vector3& worldPosition, PartInstance* part)
	{
		if (part)
		{
			G3D::Vector3 local = part->getCoordinateFrame().pointToObjectSpace(worldPosition);

			walkToPoint = local + G3D::Vector3::unitX();
			walkToPart.reset();
			setWalkToPart(part);
			setWalkToPoint(local);
		}
	}

	void Humanoid::setTargetPoint(const G3D::Vector3& value)
	{
		float tolerance = 1.0f;
		if (getTorso())
		{
			float distance = Math::taxiCabMagnitude(getTorso()->getCoordinateFrame().translation - value);
			tolerance = std::max(2.0f, distance) * 0.01f;
		}

		if (Math::taxiCabMagnitude(value - targetPoint) > tolerance)
		{
			targetPoint = value;
			raisePropertyChanged(propTargetPoint);
		}
	}

	bool Humanoid::hasWalkToPoint(G3D::Vector3& worldPosition) const
	{
		if (walkToPart && Workspace::findWorkspace(this) && Workspace::contextInWorkspace(walkToPart.get()))
		{
			worldPosition = walkToPart->getCoordinateFrame().pointToWorldSpace(walkToPoint);
			return true;
		}
		else
		{
			return false;
		}
	}

	PartInstance* Humanoid::getHeadFromCharacter(const ModelInstance* character)
	{
		return character ? dynamic_cast<PartInstance*>(character->findFirstChildByName("Head")) : NULL;
	}

	JointInstance* Humanoid::findRightShoulder() const
	{
		PartInstance* torso = getTorso();
		return torso ? rbx_static_cast<JointInstance*>(torso->findFirstChildByName("Right Shoulder")) : NULL;
	}

	boost::shared_ptr<JointInstance> newJoint(bool animated)
	{
		if (animated)
		{
			boost::shared_ptr<Motor> m = Creatable<Instance>::create<Motor>();
			m->setMaxVelocity(0.1f);
			return m;
		}
		else
		{
			boost::shared_ptr<Snap> s = Creatable<Instance>::create<Snap>();
			return s;
		}
	}

	// INFERRED: newJoint returns shared_ptr<JointInstance> here while the target calls the AutoJoint setters
	// on the same pointers; a no-op downcast (AutoJoint base at offset 0) keeps the limb pointers in registers.
	static inline AutoJoint* asAutoJoint(const boost::shared_ptr<JointInstance>& joint)
	{
		return static_cast<AutoJoint*>(joint.get());
	}

	// ModelInstance) while this header declares it out of line: the inline test below copies that body (INFERRED).
	void Humanoid::buildJoints()
	{
		ModelInstance* character = this ? dynamic_cast<ModelInstance*>(getParent()) : NULL;
		if (!character)
			return;

		PartInstance* head = getHead();
		PartInstance* torso = getTorso();
		PartInstance* rightArm = getRightArm();
		PartInstance* leftArm = getLeftArm();
		PartInstance* rightLeg = getRightLeg();
		PartInstance* leftLeg = getLeftLeg();

		if (!torso)
			return;

		boost::shared_ptr<JointInstance> rightShoulder = newJoint(true);
		boost::shared_ptr<JointInstance> leftShoulder = newJoint(true);
		boost::shared_ptr<JointInstance> rightHip = newJoint(true);
		boost::shared_ptr<JointInstance> leftHip = newJoint(true);
		boost::shared_ptr<JointInstance> neck = newJoint(false);

		rightShoulder->setName("Right Shoulder");
		leftShoulder->setName("Left Shoulder");
		rightHip->setName("Right Hip");
		leftHip->setName("Left Hip");
		neck->setName("Neck");

		asAutoJoint(rightShoulder)->setPart0(torso);
		asAutoJoint(leftShoulder)->setPart0(torso);
		asAutoJoint(rightHip)->setPart0(torso);
		asAutoJoint(leftHip)->setPart0(torso);
		asAutoJoint(neck)->setPart0(torso);

		asAutoJoint(rightShoulder)->setPart1(rightArm);
		asAutoJoint(leftShoulder)->setPart1(leftArm);
		asAutoJoint(rightHip)->setPart1(rightLeg);
		asAutoJoint(leftHip)->setPart1(leftLeg);
		asAutoJoint(neck)->setPart1(head);

		G3D::Matrix3 xPos = normalIdToMatrix3(NORM_X);
		G3D::Matrix3 xNeg = normalIdToMatrix3(NORM_X_NEG);
		G3D::Matrix3 yPos = normalIdToMatrix3(NORM_Y);

		G3D::CoordinateFrame rightShoulderP(xPos, G3D::Vector3(1.0f, 0.5f, 0.0f));
		G3D::CoordinateFrame leftShoulderP(xNeg, G3D::Vector3(-1.0f, 0.5f, 0.0f));
		G3D::CoordinateFrame rightHipP(xPos, G3D::Vector3(1.0f, -1.0f, 0.0f));
		G3D::CoordinateFrame leftHipP(xNeg, G3D::Vector3(-1.0f, -1.0f, 0.0f));
		G3D::CoordinateFrame neckP(yPos, G3D::Vector3(0.0f, 1.0f, 0.0f));

		G3D::CoordinateFrame rightArmP(xPos, G3D::Vector3(-0.5f, 0.5f, 0.0f));
		G3D::CoordinateFrame leftArmP(xNeg, G3D::Vector3(0.5f, 0.5f, 0.0f));
		G3D::CoordinateFrame rightLegP(xPos, G3D::Vector3(0.5f, 1.0f, 0.0f));
		G3D::CoordinateFrame leftLegP(xNeg, G3D::Vector3(-0.5f, 1.0f, 0.0f));
		G3D::CoordinateFrame headP(yPos, G3D::Vector3(0.0f, -0.5f, 0.0f));

		asAutoJoint(rightShoulder)->setC0(rightShoulderP);
		asAutoJoint(leftShoulder)->setC0(leftShoulderP);
		asAutoJoint(rightHip)->setC0(rightHipP);
		asAutoJoint(leftHip)->setC0(leftHipP);
		asAutoJoint(neck)->setC0(neckP);

		asAutoJoint(rightShoulder)->setC1(rightArmP);
		asAutoJoint(leftShoulder)->setC1(leftArmP);
		asAutoJoint(rightHip)->setC1(rightLegP);
		asAutoJoint(leftHip)->setC1(leftLegP);
		asAutoJoint(neck)->setC1(headP);

		rightShoulder->setParent(torso);
		leftShoulder->setParent(torso);
		rightHip->setParent(torso);
		leftHip->setParent(torso);
		neck->setParent(torso);
	}
}

namespace RBX
{
	namespace HUMAN
	{
		Balancing::Balancing(Humanoid* humanoid, float kP, float kD) : HumanoidState(humanoid), kP(kP), kD(kD) {}

		const char sRunning[] = "Running";
		const char sLanded[] = "Landed";
		const char sClimbing[] = "Climbing";

		Running::Running(Humanoid* humanoid) : Base(humanoid)
		{
			value0c = 0.25f;
		}

		Landed::Landed(Humanoid* humanoid) : Base(humanoid)
		{
			value0c = 0.45f;
		}

		Climbing::Climbing(Humanoid* humanoid) : Base(humanoid) {}

	}

	template<>
	const Name& Named<HUMAN::RunningBase, HUMAN::sRunning>::getName() const
	{
		return Name::declare<HUMAN::sRunning>();
	}

	template<>
	const Name& Named<HUMAN::RunningBase, HUMAN::sLanded>::getName() const
	{
		return Name::declare<HUMAN::sLanded>();
	}

	template<>
	const Name& Named<HUMAN::RunningBase, HUMAN::sClimbing>::getName() const
	{
		return Name::declare<HUMAN::sClimbing>();
	}

	namespace HUMAN
	{
		void RunningBase::onStep(float dt, Controller* controller)
		{
			desiredAltitude = getDesiredAltitude();
			Velocity floor = getFloorVelocity(dt);
			floorVelocity = floor.linear;
			floorRotationalVelocity = floor.rotational.y;
			desiredVelocity = computeWalkVelocity();
			desiredYRotation = 0.0f;
			if (!desiredVelocity.isZero())
			{
				Humanoid* humanoid = getHumanoid();
				desiredYRotation =
				    Math::radWrap(Math::getHeading(desiredVelocity) - humanoid->getTorsoHeading()) * 8.0f;
				if (floorFound)
				{
					float speed = desiredVelocity.length();
					desiredVelocity.x *= 0.7f;
					desiredVelocity.y = speed * 0.7f;
					desiredVelocity.z *= 0.7f;
				}
			}
		}

		void Running::onStep(float dt, Controller* controller)
		{
			RunningBase::onStep(dt, controller);
			if (onFloorStep())
				value0c = 0.25f;
			if (speedSettled())
				Humanoid::event_Running.fire(getHumanoid(), desiredVelocity.length());
		}

		void Climbing::onStep(float dt, Controller* controller)
		{
			RunningBase::onStep(dt, controller);
			if (speedSettled())
				Humanoid::event_Climbing.fire(getHumanoid(), desiredVelocity.length());
		}
	}
}

// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8datamodel/PartInstance.h"

namespace RBX
{
	class Body;

}

#define NATIVE_HUMANOID_UNIT_CONNECTOR
#include "v8datamodel/Tool.h"
#include "Network/Players.h"       // findLocalCharacter 0049aca0 (render3dAdorn 005d9c30)
#include "v8datamodel/Workspace.h" // native (read only): findWorkspace 005a3380 (render3dAdorn 005d9c30)
#include "v8datamodel/Selection.h" // FilteredSelection<PartInstance> (getIgnorePrims 005db9e0)

namespace RBX
{
	// 0045c600: defined in AppUnit454_2008WndServices.cpp (INFERRED name).
	void setCharacterRenderImportance(Instance* instance);

	void Humanoid::render3dAdorn(Adorn* adorn)
	{
		if (walkMode == CLICK_TO_MOVE)
		{
			const Instance* localCharacter = Network::Players::findLocalCharacter(this);
			const ModelInstance* model = localCharacter ? dynamic_cast<const ModelInstance*>(localCharacter) : NULL;
			Humanoid* localHumanoid = model ? model->findModifierOfType<Humanoid>() : NULL;

			if (this == localHumanoid && Workspace::findWorkspace(this))
			{
				G3D::Vector3 worldPosition;
				if (hasWalkToPoint(worldPosition))
				{
					PartInstance* head = getHead();
					if (head && head->getAlphaModifier() != 0.0f)
						renderWaypoint(adorn, worldPosition);
				}

				if (ModelInstance* character = getCharacterFromHumanoid(this))
					character->for_eachChild(&setCharacterRenderImportance);
			}
		}

		if (currentState.get())
			currentState->render3dAdorn(adorn);
	}

	Body* Humanoid::getBody(int i)
	{
		if (i == 0)
		{
			PartInstance* part = getTorso();
			Body* body = part ? part->getPrimitive()->getBody() : NULL;
			if (body)
				return (*reinterpret_cast<Body* const*>(reinterpret_cast<const char*>(body) + 0x10));
		}

		return NULL;
	}

	

	Primitive* Humanoid::getLeftLegPrimitive() const
	{
		PartInstance* part = getLeftLeg();
		return part ? part->getPrimitive() : NULL;
	}

	Primitive* Humanoid::getRightLegPrimitive() const
	{
		PartInstance* part = getRightLeg();
		return part ? part->getPrimitive() : NULL;
	}

	Primitive* Humanoid::getHeadPrimitive() const
	{
		PartInstance* part = getHead();
		return part ? part->getPrimitive() : NULL;
	}

	Primitive* Humanoid::getLeftArmPrimitive() const
	{
		PartInstance* part = getLeftArm();
		return part ? part->getPrimitive() : NULL;
	}

	Primitive* Humanoid::getRightArmPrimitive() const
	{
		PartInstance* part = getRightArm();
		return part ? part->getPrimitive() : NULL;
	}

	Body* Humanoid::getTorsoBody()
	{
		PartInstance* part = getTorso();
		return part ? part->getPrimitive()->getBody() : NULL;
	}

	Body* Humanoid::getRootBody()
	{
		Body* body = getTorsoBody();
		return body ? (*reinterpret_cast<Body* const*>(reinterpret_cast<const char*>(body) + 0x10)) : NULL;
	}

	float Humanoid::getTorsoHeading() const
	{
		if (Primitive* primitive = getTorsoPrimitive())
		{
			return Math::getHeading(primitive->getCoordinateFrame().lookVector());
		}
		else
		{
			return 0.0f;
		}
	}

	void Humanoid::checkForJointDeath()
	{
		if (Primitive* headPrimitive = getHeadPrimitive())
		{
			if (Primitive* torsoPrimitive = getTorsoPrimitive())
			{
				for (Joint* current = headPrimitive->getFirstJoint(); current != NULL;
				    current = headPrimitive->getNextJoint(current))
				{
					if (current->otherPrimitive(headPrimitive) == torsoPrimitive)
					{
						hadHeadJoint = true;
						return;
					}
				}
			}
		}

		if (hadHeadJoint)
		{
			setHealth(0.0f);
		}
	}

	void Humanoid::onEvent(const RunService* source, Stepped event)
	{
		if (world)
		{
			if (ModelInstance* character = dynamic_cast<ModelInstance*>(getParent()))
				HUMAN::HumanoidState::stepState(currentState, event.step, character->getTopPVController());

			if (getTorsoPrimitive())
				getTorsoPrimitive()->setCanCollide(false);

			checkForJointDeath();

			if (walkTimer > 0)
			{
				if (--walkTimer == 0)
					walkMode = DIRECTION_MOVE;
			}
		}
	}

	void collectAllDescendantCharacterPrims(boost::shared_ptr<Instance> descendent, std::vector<Primitive*>& primitives)
	{
		if (PartInstance* part = dynamic_cast<PartInstance*>(descendent.get()))
			primitives.push_back(part->getPrimitive());
	}

	void Humanoid::tellCameraNear(float distance)
	{
		std::vector<Primitive*> primitives;
		Humanoid* humanoid = this;
		ModelInstance* character = NULL;
		if (humanoid)
			character = dynamic_cast<ModelInstance*>(humanoid->getParent());
		if (character)
			character->visitDescendents(boost::bind(&collectAllDescendantCharacterPrims, _1, boost::ref(primitives)));

		float alphaModifier = 1.0f;
		if (distance < 3.0f)
		{
			alphaModifier = 0.0f;
		}
		else if (distance < 6.0f)
		{
			alphaModifier = 0.5f;
		}

		for (size_t i = 0; i < primitives.size(); i++)
		{
			PartInstance* part = PartInstance::fromPrimitive(primitives[i]);

			if (!dynamic_cast<Tool*>(part->getParent()))
				part->setAlphaModifier(alphaModifier);
		}
	}

	template<class Class>
	size_t ServiceProvider::doGetClassIndex()
	{
		static size_t index = newIndex();
		return index;
	}

	template<class Class>
	void ServiceProvider::callDoGetClassIndex()
	{
		doGetClassIndex<Class>();
	}

	template<class Class>
	size_t ServiceProvider::getClassIndex()
	{
		static boost::once_flag flag = BOOST_ONCE_INIT;
		boost::call_once(&callDoGetClassIndex<Class>, flag);
		return doGetClassIndex<Class>();
	}

	template<class Class>
	Class* ServiceProvider::find() const
	{
		size_t index = getClassIndex<Class>();
		if (index + 1 > serviceArray.size())
			serviceArray.resize(index + 1);
		else
		{
			Class* service = static_cast<Class*>(serviceArray[index].get());
			if (service)
				return service;
		}
		if (true)
			return NULL;
		boost::shared_ptr<Instance> item;
		if (!item)
			return NULL;
		serviceArray[index] = item;
		return static_cast<Class*>(item.get());
	}

	template<class Class>
	Class* ServiceProvider::create() const
	{
		Class* service = find<Class>();
		if (!service)
		{
			boost::shared_ptr<Class> value = Creatable<Instance>::create<Class>();
			service = value.get();
			size_t index = getClassIndex<Class>();
			serviceArray[index] = value;
			service->setParent(const_cast<ServiceProvider*>(this));
		}
		return service;
	}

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

	void Humanoid::getIgnorePrims(std::vector<const Primitive*>& ignore)
	{
		Humanoid* humanoid = this;
		ModelInstance* character = NULL;
		if (humanoid)
			character = dynamic_cast<ModelInstance*>(humanoid->getParent());
		if (character)
			character->visitDescendents(
			    boost::bind(&collectAllDescendantCharacterPrims, _1, boost::ref((std::vector<Primitive*>&)ignore)));

		if (FilteredSelection<PartInstance>* selection =
		        ServiceProvider::create<FilteredSelection<PartInstance> >(this))
		{
			const std::vector<PartInstance*>& parts = selection->items();
			for (std::vector<PartInstance*>::const_iterator it = parts.begin(); it != parts.end(); ++it)
				ignore.push_back((*it)->getPrimitive());
		}
	}

	void Humanoid::cameraSetWalkOrientation(float rad, bool noAdjust)
	{
		if (noAdjust)
		{
			setWalkRotationalVelocity(0.0f);
		}
		else
		{
			PartInstance* torso = getTorso();
			Body* body = (torso) ? torso->getPrimitive()->getBody() : NULL;

			if (body)
			{
				if (Body* root = (*reinterpret_cast<Body* const*>(reinterpret_cast<const char*>(body) + 0x10)))
				{
					G3D::Vector3 look = (root->getPV(), *reinterpret_cast<const PV*>(reinterpret_cast<const char*>(root) + 0x94)).position.lookVector();
					look.y = 0.0f;

					look.unitize();

					float lookAng = Math::radWrap(Math::angleToE0(G3D::Vector2(look.z, look.x)));
					float value = Math::radWrap(Math::radWrap(rad) - lookAng);

					if (fabs(value) < 0.1f)
						value = 0.0f;

					setWalkRotationalVelocity(value);
				}
			}
		}
	}
}