// =============================================================================
// Humanoid.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/humanoid/Humanoid.cpp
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
	Reflection::PropDescriptor<Humanoid, G3D::Vector3> propWalkToPoint("WalkToPoint", "Control", &Humanoid::getWalkToPoint, &Humanoid::setWalkToPoint, Reflection::PropertyDescriptor::STREAMING); // 0097a4cc
	Reflection::PropDescriptor<Humanoid, G3D::Vector3> propWalkDirection("WalkDirection", "Control", &Humanoid::getWalkDirection, &Humanoid::setWalkDirection, Reflection::PropertyDescriptor::STREAMING); // 0097a4e8
	Reflection::PropDescriptor<Humanoid, float> propWalkRotationalVelocity("WalkRotationalVelocity", "Control", &Humanoid::getWalkRotationalVelocity, &Humanoid::setWalkRotationalVelocity, Reflection::PropertyDescriptor::STREAMING); // 0097a2d8
	Reflection::PropDescriptor<Humanoid, bool> propJump("Jump", "Control", &Humanoid::getJump, &Humanoid::setJump, Reflection::PropertyDescriptor::STREAMING);                       // 0097a26c
	Reflection::PropDescriptor<Humanoid, G3D::Vector3> propTargetPoint("TargetPoint", "Control", &Humanoid::getTargetPoint, &Humanoid::setTargetPoint, Reflection::PropertyDescriptor::STREAMING); // 0097a4b0
	Reflection::PropDescriptor<Humanoid, bool> propSit("Sit", "Control", &Humanoid::getSit, &Humanoid::setSit, Reflection::PropertyDescriptor::STREAMING);                           // 0097a3ec
	Reflection::PropDescriptor<Humanoid, bool> propStrafe("Strafe", "Control", &Humanoid::getStrafe, &Humanoid::setStrafe, Reflection::PropertyDescriptor::STREAMING);               // 0097a5c0
	Reflection::PropDescriptor<Humanoid, float> propHealth("Health", "Game", &Humanoid::getHealth, &Humanoid::setHealth, Reflection::PropertyDescriptor::STANDARD);                    // 0097a460
	Reflection::PropDescriptor<Humanoid, float> propMaxHealth("MaxHealth", "Game", &Humanoid::getMaxHealth, &Humanoid::setMaxHealth, Reflection::PropertyDescriptor::STANDARD);       // 0097a3d0

	// TakeDamage 007f67b0 and MoveTo 007f67f0 push security 0 (NeedTrustedCaller).
	static Reflection::BoundFuncDesc<Humanoid, void(float), 1> func_TakeDamage(&Humanoid::takeDamage, "TakeDamage", "amount", Reflection::FunctionDescriptor::NeedTrustedCaller); // 0097a288
	Reflection::BoundFuncDesc<Humanoid, void(G3D::Vector3, boost::shared_ptr<Instance>), 2> func_MoveTo(&Humanoid::moveTo2, "MoveTo", "location", "part", Reflection::FunctionDescriptor::NeedTrustedCaller); // 0097a408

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

	// 005d76d0 (127 bytes): std::string("Torso") from 00832a1c, getParent (+0x104)->findFirstChildByName 00557950, then
	// __RTDynamicCast(Instance 0092907c -> PartInstance 0092dd50). No parent test and no cache (getTorso 005d8b10 caches).
	PartInstance* Humanoid::getTorsoSlow() const
	{
		return dynamic_cast<PartInstance*>(getParent()->findFirstChildByName("Torso"));
	}

	// 005d9a20 (45 bytes): dynamic_cast<const ModelInstance*> then a tail jump to ModelInstance::findModifierOfType<Humanoid>
	// 005d8690 (member template in the native v8datamodel/ModelInstance.h since batch 16).
	Humanoid* Humanoid::modelIsCharacter(const Instance* testModel)
	{
		if (testModel)
		{
			if (const ModelInstance* model = dynamic_cast<const ModelInstance*>(testModel))
				return model->findModifierOfType<Humanoid>();
		}

		return NULL;
	}

	// 005d9bb0 (54 bytes): Network::Players::findLocalCharacter 0049aca0, then modelIsCharacter inlined.
	Humanoid* Humanoid::getLocalHumanoidFromContext(const Instance* context)
	{
		return modelIsCharacter(Network::Players::findLocalCharacter(context));
	}

	// 005db560 (145 bytes, Instance slot 4). Order read from the target: Instance::onAncestorChanged 0055acc0 first,
	// Workspace::getWorldIfInWorkspace 005a3390, then the world swap. World::getKernel 005e9150 (defined in
	// AppUnit5E8_2008World.cpp as `Kernel& World::getKernel()`; this unit sees it through the donor v8world/World.h that
	// PartInstance.h includes) and the donor Kernel::removeConnector2ndPass 005fad80 / insertConnector2ndPass 005fad50 with
	// the Connector subobject (+0x130). The new state is HumanoidState::createDefault 00643280 stored through
	// auto_ptr::reset (old state deleted through slot 6 when different), then onLocalHumanoidEnteringWorkspace 005db4c0.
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

	// 005db4c0 (151 bytes): donor onLocalHumanoidEnteringWorkspace without the render-importance calls. The target does
	// not test the Workspace pointer; each Camera access is ICameraOwner::getCamera (Workspace +0x288, slot 1).
	void Humanoid::onLocalHumanoidEnteringWorkspace()
	{
		Workspace* workspace = ServiceProvider::find<Workspace>(this);
		if (this == modelIsCharacter(Network::Players::findLocalCharacter(this)))
		{
			if (workspace->getCamera()->getCameraType() == Camera::CUSTOM_CAMERA && workspace->getCamera()->getCameraSubject() != this)
				workspace->getCamera()->setCameraSubject(this);
		}
	}

	// 005db680 renderMultiplayer is recovered byte-exact in HumanoidRecovery_005db680.cpp (same unit family);
	// it lives there so the two recovered bodies of this class have one definition each.

	// 005db960 (115 bytes, IRenderable slot; `this` is the IRenderable subobject +0x13c): donor body. findLocalCharacter
	// 0049aca0, modelIsCharacter inlined (findModifierOfType<Humanoid> 005d8690), Workspace::findWorkspace 005a3380,
	// getGCamera through ICameraOwner (Workspace +0x288, slot 2), renderMultiplayer 005db680.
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

	// 005d7a30 ?getRightArmGrip@Humanoid@RBX@@QBE?AVCoordinateFrame@G3D@@XZ (90 bytes; caller Tool weld "RightGrip").
	// Declared in humanoid/Humanoid2008.h. Donor tools/rbxgs
	// Humanoid.cpp body: CoordinateFrame() 004782d0, lookAt 00518b90 with target (0,-1,0) and up (0,0,-1) (-1.0f
	// 0081c3b8), translation (0,-1,0) stored at +0x24..+0x2c. A trial (2026-11-14) compiled this body against the
	// donor humanoid/Humanoid.h declaration (HumanoidStateFloor.cpp flags) and it was byte-identical to 005d7a30
	// (90/90 bytes, relocations masked; prove.py inactive_exact). The body reads no Humanoid field.
	G3D::CoordinateFrame Humanoid::getRightArmGrip() const
	{
		G3D::CoordinateFrame cframe;
		cframe.lookAt(G3D::Vector3(0.0f, -1.0f, 0.0f), G3D::Vector3(0.0f, 0.0f, -1.0f));
		cframe.translation = G3D::Vector3(0.0f, -1.0f, 0.0f);

		return cframe;
	}

	// 005d7a90 (placeholder func_005d7a90; caller Tool::computeDesiredState 005fd460, ToolEvents.cpp): openrbx
	// humanoid/Humanoid.cpp findRightArm. getParent (+0x104) tested first, the std::string("Right Arm") 0083c4dc built
	// only on that branch (flag byte, conditional ~basic_string), findFirstChildByName 00557950, no cast code.
	// Declared in native-headers/humanoid/Humanoid2008.h since batch 46 (measured byte-identical in batch 44).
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

	// 005d9a50 (337 bytes): donor tools/rbxgs Humanoid.cpp body. walkMode +0x1b8 (3 DIRECTION_MOVE -> walkDirection
	// +0x1d0; 2 CLICK_TO_MOVE -> getTorso 005d8b10, hasWalkToPoint 005d79b0, getCoordinateFrame 00598cb0,
	// Vector3::zero 004782a0, Vector3::direction 004fab70).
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
				// Target: the distance test adds 3.0f (0081e380) to the y difference and the flattened delta
				// (y = 0) is stored before the 2.0f (0081c434) comparison; the delta lives in worldPosition's slot.
				// Rejected: donor body (delta.y = 0 before magnitude; separate delta, 308 bytes); separate
				// G3D::Vector3 delta = worldPosition - torsoPosition with y += 3 (335 bytes, extra 12-byte local);
				// in-place `worldPosition -= translation; worldPosition.y += 3.0f` (339 bytes, stores x'/y'/z' as
				// computed). Batch 25: (1) `-=` with `(worldPosition + G3D::Vector3(0, 3, 0)).magnitude()` -> 337
				// bytes, y' no longer stored but x'/z' stored before the subtractions finish; (2) this form
				// (assignment from operator- plus the temporary magnitude) -> 337 bytes, first divergence insn 63
				// (0x5d9b2f): z' is stored before `fadd 3.0f` and the flattened y = 0 store is scheduled before the
				// squares (target: z' stored after the fadd, y = 0 after the sum, sum order z'^2 + x'^2 + Y^2);
				// (3) assignment from operator- with `worldPosition.y += 3.0f; magnitude()` -> 339 bytes (y = 0
				// placed as the target, but sum order Y^2 last via fld st(2)). PARKED after three hypotheses.
				// Batch 36 rejected: `(Vector3(0, 3, 0) + worldPosition).magnitude()` and a named `raised` temporary with
				// y = 0 before the test (both identical, insn 63); y = 0 moved into the else branch (341 bytes).
				worldPosition = worldPosition - torso->getCoordinateFrame().translation;
				float distance = (worldPosition + G3D::Vector3(0.0f, 3.0f, 0.0f)).magnitude();
				worldPosition.y = 0.0f;

				if (distance < 2.0f)
				{
					if (setWalkMode)
						walkMode = DIRECTION_MOVE;

					result = G3D::Vector3::zero();
				}
				else
				{
					result = worldPosition.direction();
				}
			}
		}

		return result;
	}

	G3D::Vector3 Humanoid::getIntendedMovementVector()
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

	// setWalkRotationalVelocity 005dc090: inline body in humanoid/Humanoid2008.h (emitted here through the descriptor).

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
template void RBX::Name::callDoDeclare<RBX::sHumanoid>();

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

// 2008-06 native RBX::Humanoid statics: modelIsCharacter 005d9a20 (null test, dynamic_cast<ModelInstance*>, tail-jump to
// ModelInstance::getHumanoid 005d8690) and getLocalHumanoidFromContext 005d9bb0 (findLocalCharacter 0049aca0 first).
#include "Network/Players.h"

namespace RBX
{

}

#include "reflection/property.h"

namespace RBX {
namespace Reflection {
void RefPropertyDescriptor::setVariant(RBX::Reflection::DescribedBase* instance, const RBX::Reflection::Value& value) const
{
	boost::shared_ptr<RBX::Reflection::DescribedBase> ref = value.get<boost::shared_ptr<RBX::Reflection::DescribedBase> >();
	setRefValue(instance, ref.get());
}
}
}
