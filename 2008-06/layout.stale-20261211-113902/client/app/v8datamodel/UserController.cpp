// 2008-06 native RBX::ControllerService and controllers (inactive); evidence in
// native-headers/v8datamodel/UserController.h. Verified by tests/record_native_user_controller.py.
// Unit profile: document-swap flags plus /fp:fast (x87 constant folding in chaseTarget/updateTarget and the keyboard
// getValue bodies).
#include "v8datamodel/UserController.h"
#include "v8datamodel/PVInstance.h"
#include "util/Math.h"
#include <G3D/Vector3.h>

namespace RBX
{
	char sControllerService[] = "ControllerService"; // 009510b4

	// Template members the shared headers only declare (same definitions as TimerService.cpp).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}

#pragma warning (push)
#pragma warning (disable : 4355) // warning C4355: 'this' : used in base member initializer list

	ControllerService::ControllerService()
		: playerController(NULL),
		  hardwareDevice(NULL),
		  keyboardPrimaryController(new KeyboardPrimaryController(this)),
		  keyboardSecondaryController(new KeyboardSecondaryController(this)),
		  nullController(new NullController)
	{
	}

#pragma warning (pop)

	G3D::ReferenceCountedPointer<Controller> ControllerService::getController(Controller::ControllerType type, const PVInstance* controlledInstance)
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

		if (chaseAngle > Math::pi() * 144.0f/360.0f)
		{
			leftInput = -0.9f;
			rightInput = 0.9f;
		}
		else if (chaseAngle < Math::pi() * -144.0f/360.0f)
		{
			leftInput = 0.9f;
			rightInput = -0.9f;
		}
		else if (chaseAngle > Math::pi() * 54.0/360.0)
		{
			leftInput = 0.0f;
			rightInput = 0.9f;
		}
		else if (chaseAngle < Math::pi() * -54.0/360.0)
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
		buffer[Controller::RIGHT_LEFT_INPUT] = chaseAngle * (1.0f/Math::pi());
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
			// The donor's Instance::queryTypedChild<PVInstance>((int)i), which the native Instance.h does not declare.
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

	// 005cb0e0 (exact under the unit profile /fp:fast; /fp:precise breaks chaseTarget 005ca430).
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

	// 005caba0 (registry placeholder func_005caba0): PlayerController::getHardwareDevice, called by onEvent 005cb530;
	// controllerService weak_ptr (+0x20/+0x24) expired test, lock 005cab00, ControllerService +0x130. Openrbx 2007 shape.
	const UserInputBase* PlayerController::getHardwareDevice() const
	{
		return controllerService.expired() ? NULL : controllerService.lock()->getHardwareDevice();
	}

	// 005cb530 PlayerController::onEvent(const RunService*, Heartbeat) (748 bytes, Listener slot, this adjusted by
	// -0xc, `ret 0xc`): NOT BUILT (parked, header gaps; no donor body). Decoded flow: hardware = getHardwareDevice()
	// 005caba0; controlledInstance weak_ptr lock 005cab00 (released at once); character test
	// Players::findLocalCharacter 0049aca0 == locked instance -> Humanoid::modelIsCharacter 005d9a20; Workspace
	// find 00491e50; camera = workspace +0x288 vtable slot 1; MovementKeys keys; hardware->getMovementKeys 005ce960.
	// Rotation keys (keys +0/+1 vs +2/+3) -> camera 005cc810(float: 005ca3e0 * heartbeat step * 008378c0) and
	// ++stepsRotating (+0x1c from the Listener this), else stepsRotating = 0; walk keys -> Humanoid::setWalkDirection
	// 005dbf80 from the camera lookVector 005187f0 / unitize 00518470 scaled by the MovementKeys float getters
	// 005ca400 / 005ca3c0, Camera::isFirstPersonCamera 005ccb00 -> Humanoid::setStrafe 005dc230; keys.space ->
	// setSit(false) 005dc2b0 + setJump(true) 005dc270; finally hardware 005ca390. Blockers (proposals):
	// util/MovementKeys.h lacks the three float getters 005ca3c0 / 005ca3e0 / 005ca400 (any() is 005a0160);
	// UserInputBase.h lacks 005ca390; the Camera member 005cc810 is unnamed in the registry.
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class RBX::ComputeProp<G3D::ReferenceCountedPointer<RBX::Controller>,RBX::PVInstance>;
template class boost::shared_ptr<RBX::PVInstance const >;
template class boost::weak_ptr<RBX::ControllerService>;

// Name registrations emitted by this unit (bytes and sX relocation identity proven against the 2008-06 client).
template void RBX::Name::callDoDeclare<RBX::sControllerService>();

#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/ResizeTool.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/PartInstance.h"

namespace RBX {
class HandleHitTest {
public:
    static bool hitTestHandleLocal(const Extents&, const G3D::CoordinateFrame&, const G3D::Ray&, G3D::Vector3&, NormalId&);
};
void ResizeTool::findTargetPV(const UIEvent& inputObject) {
    ServiceClient<Selection> selection(static_cast<Instance*>(workspace));
    std::vector<boost::shared_ptr<Instance> >::const_iterator it;
    for (it = selection->selection->begin(); it != selection->selection->end(); ++it) {
        if (PartInstance* part = dynamic_cast<PartInstance*>(it->get())) {
            G3D::Ray gridRay(getUnitMouseRay(inputObject));
            if (HandleHitTest::hitTestHandleLocal(part->getExtentsLocal(), part->getLocation(), gridRay, hitPointGrid, localNormalId)) {
                targetPV = shared_from(part);
                return;
            }
        }
    }
    targetPV.reset();
}
}

// INFERRED: sub_005a0160 (placeholder name for 005a0160 from the identity tier): tests the four WASD flags (+4..+7) of MovementKeys; body byte-proved
#include "util/MovementKeys.h"

namespace RBX {
bool MovementKeys::sub_005a0160() const
{
    return w || s || a || d;
}
}

// INFERRED: sub_0045d950 (placeholder name for 0045d950 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/Name.h"
#include "v8datamodel/ForceField.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_0045d950()
{
	return Creatable<Instance>::create<ForceField>();
}

}

// INFERRED: CWnd::Default is protected, and the flag at +0xa8 is a byte member of the
// CWnd-derived class. The class is unknown, so the target is a fixed-name extern "C" helper.
extern "C" long __fastcall fn_006a0c68(void* self);

struct Fn0045aff0Self {
    char pad[0xa8];
    unsigned char flag; // INFERRED: byte tested at +0xa8
};

extern "C" int __fastcall fn_0045aff0(Fn0045aff0Self* self, int unusedEdx, int arg1)
{
    if (self->flag != 0) {
        return fn_006a0c68(self);
    }
    return 1;
}

// INFERRED: operator new is really a 1-arg cdecl (only 0x28 is pushed).
extern "C" void* fn_006a0920(unsigned size);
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

    static void* operator new(unsigned size)
    {
        return fn_006a0920(size);
    }
    static void operator delete(void*) {}

    HolderClone(const void* heldSrc);   // defined elsewhere (fn_00555f00)
};

// holder::clone() const  ->  return new holder(held);
extern "C" HolderClone* __fastcall fn_00555f70(HolderClone* self, int unusedEdx)
{
    return new HolderClone((const char*)self + 8);
}

// 00638d40: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
// INFERRED: std::allocator<void> (signal path: caller 00639b00) over the byte-identical [('ctor', 'functionN', 'fb')]
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "reflection/signal.h"

typedef RBX::Reflection::SignalDescImpl<1,void (int)>::GenericSlotAdapter F;
template boost::function1<void, int, std::allocator<void> >::function1(F, boost::enable_if_c<(boost::type_traits::ice_not<(boost::is_integral<F>::value)>::value), int>::type);
