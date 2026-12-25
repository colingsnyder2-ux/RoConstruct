// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/UserController.h"
#include "v8datamodel/PVInstance.h"
#include "v8datamodel/Workspace.h"
#include "tool/ResizeTool.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Camera.h"
#include "humanoid/Humanoid2008.h"
#include "Network/Players.h"
#include "util/MovementKeys.h"
#include "util/UserInputBase.h"
#include <string>
#include "reflection/signal.h"
#include "reflection/reflection.inl"

namespace RBX
{
	char sControllerService[] = "ControllerService"; // 009510b4

#pragma warning(push)
#pragma warning(disable : 4355) // warning C4355: 'this' : used in base member initializer list

	ControllerService::ControllerService()
	    : playerController(NULL),
	      hardwareDevice(NULL),
	      keyboardPrimaryController(new KeyboardPrimaryController(this)),
	      keyboardSecondaryController(new KeyboardSecondaryController(this)),
	      nullController(new NullController)
	{
	}

#pragma warning(pop)

	G3D::ReferenceCountedPointer<Controller> ControllerService::getController(
	    Controller::ControllerType type, const PVInstance* controlledInstance)
	{
		switch (type)
		{
		case Controller::PLAYER_CONTROLLER:
			return new PlayerController(this, controlledInstance);

		case Controller::PRIMARY_CONTROLLER:
			return keyboardPrimaryController;

		case Controller::SECONDARY_CONTROLLER:
			return keyboardSecondaryController;

		case Controller::AI_CHASE_CONTROLLER:
			return new AIChaseController(controlledInstance);

		case Controller::AI_FLEE_CONTROLLER:
			return new AIFleeController(controlledInstance);

		default:
			return nullController;
		}
	}

	const UserInputBase* HardwareController::getHardwareDevice() const
	{
		return controllerService ? controllerService->getHardwareDevice() : NULL;
	}

	// Both keyboard getValue bodies inline UserInputBase::altKeyDown (keyDown RALT 0x133 / LALT 0x134 through the
	// cached device) and call the out-of-line ctrlKeyDown (0045aec0) on a re-fetched device. The out-of-line
	// altKeyDown copy 005ca390 of this unit shows altKeyDown was an inline header member in 2008, while the core
	// util/UserInputBase.h declares it out of line (proposal); this file-local helper copies that inline body.
	// INFERRED: 005ca390 body (keyDown(0x133) || keyDown(0x134)) and the inlined copies in 005ca500 / 005ca760.
	static inline bool inlineAltKeyDown(const UserInputBase* device)
	{
		return device->keyDown(SDLK_RALT) || device->keyDown(SDLK_LALT);
	}

	// 005ca500
	float KeyboardPrimaryController::getValue(Controller::InputType inputType) const
	{
		if (!getHardwareDevice())
			return 0.0f;
		const UserInputBase* hardware = getHardwareDevice();

		switch (inputType)
		{
		case Controller::UP_DOWN_INPUT:
			return hardware->keyDown(SDLK_SPACE) ? 1.0f : 0.0f;
		case Controller::BUTTON_1_INPUT:
			return hardware->keyDown(SDLK_1) ? 1.0f : 0.0f;
		case Controller::BUTTON_2_INPUT:
			return hardware->keyDown(SDLK_2) ? 1.0f : 0.0f;
		case Controller::BUTTON_3_INPUT:
			return hardware->keyDown(SDLK_3) ? 1.0f : 0.0f;
		case Controller::BUTTON_4_INPUT:
			return hardware->keyDown(SDLK_4) ? 1.0f : 0.0f;
		case Controller::BUTTON_3_4_INPUT:
			return hardware->keyDown(SDLK_3) ? 1.0f : (getHardwareDevice()->keyDown(SDLK_4) ? -1.0f : 0.0f);
		default:
			break;
		}

		if (inlineAltKeyDown(hardware))
			return 0.0f;
		if (getHardwareDevice()->ctrlKeyDown())
			return 0.0f;

		bool forward = getHardwareDevice()->keyDown(SDLK_u);
		bool backward = getHardwareDevice()->keyDown(SDLK_j);
		bool left = getHardwareDevice()->keyDown(SDLK_h);
		bool right = getHardwareDevice()->keyDown(SDLK_k);

		switch (inputType)
		{
		case Controller::RIGHT_LEFT_INPUT:
			return left ? 1.0f : (right ? -1.0f : 0.0f);
		case Controller::BACK_FORWARD_INPUT:
			return forward ? 1.0f : (backward ? -1.0f : 0.0f);
		case Controller::LEFT_TRACK_INPUT:
			if ((forward && !left) || (right && !backward) || (forward && right))
				return 1.0f;
			if ((backward && !right) || (left && !forward) || (backward && left))
				return -1.0f;
			return 0.0f;
		case Controller::RIGHT_TRACK_INPUT:
			if ((forward && !right) || (left && !backward) || (forward && left))
				return 1.0f;
			if ((backward && !left) || (right && !forward) || (backward && right))
				return -1.0f;
			return 0.0f;
		default:
			return 0.0f;
		}
	}

	// 005ca760
	float KeyboardSecondaryController::getValue(Controller::InputType inputType) const
	{
		if (!getHardwareDevice())
			return 0.0f;
		const UserInputBase* hardware = getHardwareDevice();

		switch (inputType)
		{
		case Controller::UP_DOWN_INPUT:
			return hardware->keyDown(SDLK_RSHIFT) ? 1.0f : 0.0f;
		default:
			break;
		}

		if (inlineAltKeyDown(hardware))
			return 0.0f;
		if (getHardwareDevice()->ctrlKeyDown())
			return 0.0f;

		bool forward = getHardwareDevice()->keyDown(SDLK_w);
		bool backward = getHardwareDevice()->keyDown(SDLK_s);
		bool left = getHardwareDevice()->keyDown(SDLK_a);
		bool right = getHardwareDevice()->keyDown(SDLK_d);

		switch (inputType)
		{
		case Controller::RIGHT_LEFT_INPUT:
			return left ? 1.0f : (right ? -1.0f : 0.0f);
		case Controller::BACK_FORWARD_INPUT:
			return forward ? 1.0f : (backward ? -1.0f : 0.0f);
		case Controller::LEFT_TRACK_INPUT:
			if ((forward && !left) || (right && !backward) || (forward && right))
				return 1.0f;
			if ((backward && !right) || (left && !forward) || (backward && left))
				return -1.0f;
			return 0.0f;
		case Controller::RIGHT_TRACK_INPUT:
			if ((forward && !right) || (left && !backward) || (forward && left))
				return 1.0f;
			if ((backward && !left) || (right && !forward) || (backward && right))
				return -1.0f;
			return 0.0f;
		default:
			return 0.0f;
		}
	}

	AIController::AIController(const PVInstance* controlledInstance)
	    : SteppingController(controlledInstance),
	      retargetTime(0.0f)
	{
		for (int i = 0; i < Controller::NUM_INPUT_TYPES; i++)
		{
			buffer[i] = 0.0f;
		}

		buffer[Controller::CONSTANT_INPUT] = 1.0f;
	}

	AIController::~AIController() {}

	float AIController::getValue(Controller::InputType inputType) const
	{
		return buffer[inputType];
	}

	void AIController::chaseTarget(const G3D::Vector3& localChasePoint)
	{
		float chaseAngle = atan2f(-localChasePoint.x, -localChasePoint.z);
		float leftInput, rightInput;

		if (chaseAngle > Math::pi() * 144.0f / 360.0f)
		{
			leftInput = -0.9f;
			rightInput = 0.9f;
		}
		else if (chaseAngle < Math::pi() * -144.0f / 360.0f)
		{
			leftInput = 0.9f;
			rightInput = -0.9f;
		}
		else if (chaseAngle > Math::pi() * 54.0 / 360.0)
		{
			leftInput = 0.0f;
			rightInput = 0.9f;
		}
		else if (chaseAngle < Math::pi() * -54.0 / 360.0)
		{
			leftInput = 0.9f;
			rightInput = 0.0f;
		}
		else
		{
			leftInput = 0.9f;
			rightInput = 0.9f;
		}

		buffer[Controller::LEFT_TRACK_INPUT] = leftInput;
		buffer[Controller::RIGHT_TRACK_INPUT] = rightInput;
		buffer[Controller::RIGHT_LEFT_INPUT] = chaseAngle * (1.0f / Math::pi());
		buffer[Controller::BACK_FORWARD_INPUT] = localChasePoint.z < 0.0f ? 0.9f : 0.0f;
	}

	G3D::Vector3 AIController::getLocalTargetPosition() const
	{
		G3D::Vector3 result;

		boost::shared_ptr<const PVInstance> lockPV = controlledInstance.lock();
		boost::shared_ptr<const PVInstance> lockTarget = target.lock();

		if (lockPV && lockTarget)
		{
			G3D::CoordinateFrame controlledCoord = lockPV->getLocation();
			G3D::Vector3 targetLoc = lockTarget->getLocation().translation;

			result = controlledCoord.pointToObjectSpace(targetLoc);
		}

		return result;
	}

	void AIController::updateTarget(Controller::ControllerType excludeType, float time)
	{
		if (time < retargetTime)
			return;

		retargetTime = time + G3D::uniformRandom(1.0f, 3.0f);

		boost::shared_ptr<const PVInstance> pvLock = controlledInstance.lock();
		if (!pvLock)
			return;

		const PVInstance* pvRoot = pvLock->getTypedRoot<PVInstance>();
		if (!pvRoot)
			return;

		float bestDistance = 1e+20f;
		G3D::CoordinateFrame controlledCoord = pvLock->getLocation();

		for (size_t i = 0; i < pvRoot->numChildren(); i++)
		{
			const PVInstance* current = dynamic_cast<const PVInstance*>((*pvRoot->children)[(int)i].get());

			if (current && current != pvLock.get() && current->isChaseable() &&
			    current->getTopPVController()->getControllerType() != excludeType)
			{
				float distance = (current->getLocation().translation - controlledCoord.translation).magnitude();
				if (distance < bestDistance)
				{
					bestDistance = distance;
					target = shared_from(current);
				}
			}
		}
	}

	void AIChaseController::updateBuffer(float time)
	{
		updateTarget(Controller::AI_CHASE_CONTROLLER, time);

		if (!target.expired())
		{
			chaseTarget(getLocalTargetPosition());
		}
		else
		{
			buffer[Controller::LEFT_TRACK_INPUT] = -1.0f;
			buffer[Controller::RIGHT_TRACK_INPUT] = 1.0f;
			buffer[Controller::RIGHT_LEFT_INPUT] = 1.0f;
		}
	}

	// 005cb0e0
	void AIFleeController::updateBuffer(float time)
	{
		updateTarget(Controller::AI_FLEE_CONTROLLER, time);

		if (!target.expired())
		{
			chaseTarget(-getLocalTargetPosition());
		}
	}

	SteppingController::SteppingController(const PVInstance* _controlledInstance)
	    : runService(shared_from(ServiceProvider::create<RunService>(_controlledInstance))),
	      controlledInstance(shared_from(_controlledInstance))
	{
		Notifier<RunService, Heartbeat>::connect(runService, this);
	}

	SteppingController::~SteppingController()
	{
		Notifier<RunService, Heartbeat>::disconnect(runService, this);
	}

	PlayerController::PlayerController(ControllerService* _controllerService, const PVInstance* _controlledInstance)
	    : SteppingController(_controlledInstance),
	      controllerService(shared_from(_controllerService)),
	      stepsRotating(0)
	{
	}

	// 005caba0: PlayerController::getHardwareDevice, called by onEvent 005cb530;
	// controllerService weak_ptr (+0x20/+0x24) expired test, lock 005cab00, ControllerService +0x130. Openrbx 2007 shape.
	const UserInputBase* PlayerController::getHardwareDevice() const
	{
		return controllerService.expired() ? NULL : controllerService.lock()->getHardwareDevice();
	}

	void PlayerController::onEvent(const RunService*, Heartbeat event) // 005cb530
	{
		const UserInputBase* hardware = getHardwareDevice();
		Humanoid* humanoid = 0;
		const PVInstance* controlled = controlledInstance.lock().get();
		ModelInstance* character = Network::Players::findLocalCharacter(controlled);
		if (controlled == character)
			humanoid = Humanoid::modelIsCharacter(character);
		Workspace* workspace = Workspace::findWorkspace(character);
		if (hardware && humanoid && workspace)
		{
			Camera* camera = workspace->getCamera();
			MovementKeys keys;
			hardware->getMovementKeys(keys);
			if (keys.arrowKeyDown())
			{
				if (keys.left || keys.right)
				{
					camera->panRadians(keys.leftRightArrow() * event.step * 1.8f);
					++stepsRotating;
				}
				else
					stepsRotating = 0;
				float amount = keys.up ? 1.f : (keys.down ? -1.f : 0.f);
				G3D::Vector3 forward = camera->getCameraCoordinateFrame().lookVector();
				forward.y = 0.f;
				forward.unitize(.000001f);
				G3D::Vector3 walk = G3D::Vector3(forward.x, 0.f, forward.z) * amount;
				humanoid->setWalkDirection(walk);
			}
			else if (keys.sub_005a0160())
			{
				float forwardAmount = keys.forwardBackwardASDW();
				float leftAmount = keys.leftRightASDW();
				G3D::Vector3 forward = camera->getCameraCoordinateFrame().lookVector();
				forward.y = 0.f;
				forward.unitize(.000001f);
				G3D::Vector3 walk = G3D::Vector3(forward.x, 0.f, forward.z) * forwardAmount;
				walk += G3D::Vector3(forward.z, 0.f, -forward.x) * leftAmount;
				if (walk.squaredLength() > 1.f)
					walk.unitize(.000001f);
				humanoid->setWalkDirection(walk);
				if (camera->isFirstPersonCamera())
					humanoid->setStrafe(true);
				else
					humanoid->setStrafe(false);
			}
			else
				humanoid->setWalkDirection(G3D::Vector3::zero());
			if (keys.space)
			{
				humanoid->setSit(false);
				humanoid->setJump(true);
			}
			hardware->ctrlKeyDown();
		}
	}

	class HandleHitTest
	{
	public:
		static bool hitTestHandleLocal(
		    const Extents&, const G3D::CoordinateFrame&, const G3D::Ray&, G3D::Vector3&, NormalId&);
	};

	void ResizeTool::findTargetPV(const UIEvent& inputObject)
	{
		ServiceClient<Selection> selection(static_cast<Instance*>(workspace));
		std::vector<boost::shared_ptr<Instance> >::const_iterator it;
		for (it = selection->selection->begin(); it != selection->selection->end(); ++it)
		{
			if (PartInstance* part = dynamic_cast<PartInstance*>(it->get()))
			{
				G3D::Ray gridRay(getUnitMouseRay(inputObject));
				if (HandleHitTest::hitTestHandleLocal(
				        part->getExtentsLocal(), part->getLocation(), gridRay, hitPointGrid, localNormalId))
				{
					targetPV = shared_from(part);
					return;
				}
			}
		}
		targetPV.reset();
	}
}

// INFERRED: CWnd::Default is protected, and the flag at +0xa8 is a byte member of the
// CWnd-derived class. The class is unknown, so the target is a fixed-name extern "C" helper.
extern "C" long __fastcall fn_006a0c68(void* self);

struct Fn0045aff0Self
{
	char pad[0xa8];
	unsigned char flag; // INFERRED: byte tested at +0xa8
};

extern "C" int __fastcall fn_0045aff0(Fn0045aff0Self* self, int unusedEdx, int arg1)
{
	if (self->flag != 0)
	{
		return fn_006a0c68(self);
	}
	return 1;
}

// INFERRED: operator new is really a 1-arg cdecl (only 0x28 is pushed).
extern "C" int __fastcall fn_00555f00(void* self, int unusedEdx, int a1);

// INFERRED: the real copy-constructor (fn_00555f00) is a true __thiscall member
// returning 'this'. It is declared here as a member so the compiler emits a
// plain thiscall (no edx setup) and reuses the returned eax as the result of
// the new-expression. The linker alias below ties it to the fn_ symbol.
#pragma comment(linker, "/alternatename:??0HolderClone@@QAE@PBX@Z=@fn_00555f00@12")

// INFERRED: layout of holder<boost::function<void(shared_ptr<Instance>)>>:
// vptr at 0, 'held' at +8, total size 0x28.
struct HolderClone
{
	char data[0x28];

	static void* operator new(unsigned size) { return ::operator new(size); }

	static void operator delete(void*) {}

	HolderClone(const void* heldSrc); // defined elsewhere (fn_00555f00)
};

// holder::clone() const  ->  return new holder(held);
extern "C" HolderClone* __fastcall fn_00555f70(HolderClone* self, int unusedEdx)
{
	return new HolderClone((const char*)self + 8);
}

// 00638d40: boost machinery instantiated for the functor whose typeid the binary names here
// INFERRED: std::allocator<void> (signal path: caller 00639b00) over the byte-identical [('ctor', 'functionN', 'fb')]

typedef RBX::Reflection::SignalDescImpl<1, void(int)>::GenericSlotAdapter F;

template class RBX::ComputeProp<G3D::ReferenceCountedPointer<RBX::Controller>, RBX::PVInstance>;
template class boost::shared_ptr<RBX::PVInstance const>;
template class boost::weak_ptr<RBX::ControllerService>;
template void RBX::Name::callDoDeclare<RBX::sControllerService>();
template boost::function1<void, int, std::allocator<void> >::function1(
    F, boost::enable_if_c<(boost::type_traits::ice_not<(boost::is_integral<F>::value)>::value), int>::type);
