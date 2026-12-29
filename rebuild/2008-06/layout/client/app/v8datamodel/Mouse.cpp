// Mouse.cpp
// Mouse command state, drag utilities, rigid-body kinematics, and base joints.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Mouse.h"
#include "v8datamodel/Feature.h"

#include "v8datamodel/ClickDetector.h"
#include "Network/Players.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/UserController.h"
#include "humanoid/Humanoid.h"
#include "v8tree/ServiceFind.h"
#include "v8datamodel/Filters.h"
#include "v8world/ContactManager.h"
#include "v8datamodel/IEquipable.h"
#include "util/Sound.h"
#include "AppDraw/Draw.h"
#include "tool/SurfaceTools.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8tree/InstanceAncestry.h"
#include "tool/DragUtilities.h"
#include "v8datamodel/PartInstance.h"
#include "tool/Dragger.h"
namespace RBX
{
	const char sMouse[] = "Mouse";

	static Reflection::SignalDesc<Mouse, void(void)> event_Move("Move");
	static Reflection::SignalDesc<Mouse, void(void)> event_Idle("Idle");
	static Reflection::SignalDesc<Mouse, void(void)> event_Button1Down("Button1Down");
	static Reflection::SignalDesc<Mouse, void(void)> event_Button2Down("Button2Down");
	static Reflection::SignalDesc<Mouse, void(void)> event_Button1Up("Button1Up");
	static Reflection::SignalDesc<Mouse, void(void)> event_Button2Up("Button2Up");
	static Reflection::SignalDesc<Mouse, void(void)> event_WheelForward("WheelForward");
	static Reflection::SignalDesc<Mouse, void(void)> event_WheelBackward("WheelBackward");
	static Reflection::SignalDesc<Mouse, void(std::string)> event_KeyDown("KeyDown", "Key");
	static Reflection::PropDescriptor<Mouse, G3D::CoordinateFrame> prop_Hit(
	    "Hit", "Data", &Mouse::getHit, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<Mouse, G3D::CoordinateFrame> prop_Origin(
	    "Origin", "Data", &Mouse::getOrigin, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::RefPropDescriptor<Mouse, PartInstance> prop_Target(
	    "Target", "Data", &Mouse::getTarget, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<Mouse, int> prop_X(
	    "X", "Data", &Mouse::getX, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<Mouse, int> prop_Y(
	    "Y", "Data", &Mouse::getY, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<Mouse, int> prop_ViewSizeX(
	    "ViewSizeX", "Data", &Mouse::getViewSizeX, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<Mouse, int> prop_ViewSizeY(
	    "ViewSizeY", "Data", &Mouse::getViewSizeY, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<Mouse, TextureId> prop_Icon(
	    "Icon", "Data", &Mouse::getIcon, &Mouse::setIcon, Reflection::PropertyDescriptor::STANDARD);

	// Returns the part under the mouse.
	PartInstance* Mouse::getTarget() const
	{
		checkActive();

		if (command)
			return command->getPart(lastEvent, NULL);
		else
			return NULL;
	}

	// Returns the mouse ray as a frame looking along it.
	G3D::CoordinateFrame Mouse::getOrigin() const
	{
		checkActive();

		G3D::Ray ray;

		if (command)
			ray = command->getUnitMouseRay(lastEvent);

		G3D::CoordinateFrame origin(ray.origin);
		origin.lookAt(ray.origin + ray.direction);

		return origin;
	}

	// Returns a frame looking along the mouse ray, positioned at the point it hits.
	G3D::CoordinateFrame Mouse::getHit() const
	{
		checkActive();

		G3D::CoordinateFrame origin = getOrigin();

		if (command)
			command->getPartByLocalCharacter(lastEvent, origin.translation);

		return origin;
	}

	// Caches each input event and fires the matching script signal.
	void Mouse::update(const UIEvent& uiEvent)
	{
		switch (uiEvent.eventType)
		{
			case UIEvent::MOUSE_MOVE:
				cacheUIEvent(uiEvent);
				event_Move.fire(this);
				break;
			case UIEvent::MOUSE_IDLE:
				cacheUIEvent(uiEvent);
				event_Idle.fire(this);
				break;
			case UIEvent::MOUSE_LEFT_BUTTON_DOWN:
				cacheUIEvent(uiEvent);
				event_Button1Down.fire(this);
				break;
			case UIEvent::MOUSE_LEFT_BUTTON_UP:
				cacheUIEvent(uiEvent);
				event_Button1Up.fire(this);
				break;
			case UIEvent::MOUSE_RIGHT_BUTTON_DOWN:
				cacheUIEvent(uiEvent);
				event_Button2Down.fire(this);
				break;
			case UIEvent::MOUSE_RIGHT_BUTTON_UP:
				cacheUIEvent(uiEvent);
				event_Button2Up.fire(this);
				break;
			case UIEvent::MOUSE_WHEEL_FORWARD:
				event_WheelForward.fire(this);
				break;
			case UIEvent::MOUSE_WHEEL_BACKWARD:
				event_WheelBackward.fire(this);
				break;
			case UIEvent::KEY_DOWN:
				event_KeyDown.fire(this, std::string(1, (char)uiEvent.key));
				break;
		}
	}

	// Native template instantiations.

	char sClickDetector[] = "ClickDetector";

	Reflection::SignalDesc<ClickDetector, void(void)> ClickDetector::event_MouseClick("MouseClick");
	static Reflection::PropDescriptor<ClickDetector, bool> desc_FrontendMouseClick("FrontendMouseClick", "Behavior",
	    &ClickDetector::getFrontendMouseClick, &ClickDetector::setFrontendMouseClick,
	    Reflection::PropertyDescriptor::STREAMING);
	Reflection::BoundProp<float, 1> ClickDetector::prop_MaxActivationDistance("MaxActivationDistance", "Data",
	    &ClickDetector::maxActivationDistance, Reflection::PropertyDescriptor::STANDARD);

	ClickDetector::ClickDetector() : zeroInitialized(0), maxActivationDistance(32.0f)
	{
		setName("ClickDetector");
	}

	ClickDetector::~ClickDetector() {}

	bool ClickDetector::askSetParent(const Instance* instance) const
	{
		return dynamic_cast<const PartInstance*>(instance) != 0 || dynamic_cast<const ModelInstance*>(instance) != 0;
	}

	void ClickDetector::setFrontendMouseClick(bool value)
	{
		if (ServiceProvider::findServiceProvider(this) && Network::Players::backendProcessing(this, true))
			event_MouseClick.fire(this);
	}

	// Fires the click if within range, on the client and, where allowed, the server.
	void ClickDetector::click(PartInstance* part, float distance)
	{
		if (distance < maxActivationDistance)
		{
			frontendMouseClick = !frontendMouseClick;
			raisePropertyChanged(desc_FrontendMouseClick);
			if (Network::Players::backendProcessing(this, true))
				event_MouseClick.fire(this);
		}
	}

	// Looks up the part's ancestors for a detector in range, optionally clicking it.
	bool ClickDetector::isClickable(PartInstance* part, float distance, bool raiseClickedEvent)
	{
		if (part)
		{
			Instance* instance = part;
			do
			{
				ClickDetector* detector = instance->findFirstChildOfType<ClickDetector>();
				if (detector && distance < detector->maxActivationDistance)
				{
					if (raiseClickedEvent)
						detector->click(part, distance);
					return true;
				}
				instance = instance->getParent();
			} while (instance && !dynamic_cast<Workspace*>(instance));
		}
		return false;
	}

	extern const char sSelection[] = "Selection";

	void Selection::removeFilteredSelection(ISelectionBase* fs)
	{
		filteredSelections.erase(std::find(filteredSelections.begin(), filteredSelections.end(), fs));
	}
}

static RBX::Reflection::BoundFuncDesc<RBX::Selection,
    boost::shared_ptr<const std::vector<boost::shared_ptr<RBX::Instance> > >(void), 0>
    func_getSelection(&RBX::Selection::getSelection2, "Get", RBX::Reflection::FunctionDescriptor::AnyCaller);
static RBX::Reflection::BoundFuncDesc<RBX::Selection,
    void(boost::shared_ptr<const std::vector<boost::shared_ptr<RBX::Instance> > >), 1>
    func_setSelection(
        &RBX::Selection::setSelection, "Set", "selection", RBX::Reflection::FunctionDescriptor::AnyCaller);

namespace RBX
{
	void Selection::addFilteredSelection(ISelectionBase* fs)
	{
		filteredSelections.push_back(fs);
	}

	// Adds the instance to the selection, or removes it if it is already selected.
	void Selection::toggleSelection(Instance* instance)
	{
		boost::shared_ptr<Instance> shared = shared_from(instance);
		boost::shared_ptr<std::vector<boost::shared_ptr<Instance> > > sel = selection.write();
		std::vector<boost::shared_ptr<Instance> >::iterator found = std::find(sel->begin(), sel->end(), shared);
		if (found == sel->end())
		{
			sel->push_back(shared);
			instance->Notifier<Instance, AncestorChanged>::addListener(this);
			raiseAdded(shared);
		}
		else
		{
			sel->erase(found);
			instance->Notifier<Instance, AncestorChanged>::removeListener(this);
			raiseRemoved(shared);
		}
	}

	namespace Reflection
	{
		template <>
		boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >&
		Value::convert<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >()
		{
			boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >* result =
			    boost::any_cast<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >(&value);
			if (!result)
			{
				std::string message("Unable to cast value to Objects");
				throw std::runtime_error(message);
			}
			return *result;
		}

		template <>
		int& Value::convert<int>()
		{
			if (isType<float>())
			{
				value = G3D::iRound(boost::any_cast<float>(value));
				_type = &Type::singleton<int>();
			}
			if (isType<double>())
			{
				value = G3D::iRound(boost::any_cast<double>(value));
				_type = &Type::singleton<int>();
			}
			if (isType<bool>())
			{
				value = (int)(boost::any_cast<bool>(value) != 0);
				_type = &Type::singleton<int>();
			}
			return genericConvert<int>();
		}

		template <>
		bool& Value::convert<bool>()
		{
			if (isType<int>())
			{
				value = boost::any_cast<int>(value) != 0;
				_type = &Type::singleton<bool>();
			}
			if (isType<float>())
			{
				value = boost::any_cast<float>(value) != 0.0f;
				_type = &Type::singleton<bool>();
			}
			if (isType<double>())
			{
				value = boost::any_cast<double>(value) != 0.0;
				_type = &Type::singleton<bool>();
			}
			return genericConvert<bool>();
		}

		template <>
		double& Value::convert<double>()
		{
			if (isType<int>())
			{
				value = (double)boost::any_cast<int>(value);
				_type = &Type::singleton<double>();
			}
			if (isType<bool>())
			{
				value = (double)(int)(boost::any_cast<bool>(value) != 0);
				_type = &Type::singleton<double>();
			}
			if (isType<float>())
			{
				value = (double)boost::any_cast<float>(value);
				_type = &Type::singleton<double>();
			}
			return genericConvert<double>();
		}

		template <>
		G3D::Vector3& Value::convert<G3D::Vector3>()
		{
			return genericConvert<G3D::Vector3>();
		}

		template <>
		G3D::CoordinateFrame& Value::convert<G3D::CoordinateFrame>()
		{
			return genericConvert<G3D::CoordinateFrame>();
		}

		template <>
		G3D::Vector2int16& Value::convert<G3D::Vector2int16>()
		{
			return genericConvert<G3D::Vector2int16>();
		}

		template <>
		G3D::Color3& Value::convert<G3D::Color3>()
		{
			return genericConvert<G3D::Color3>();
		}

		template <>
		BrickColor& Value::convert<BrickColor>()
		{
			return genericConvert<BrickColor>();
		}

		template <>
		ContentId& Value::convert<ContentId>()
		{
			if (isType<std::string>())
			{
				value = ContentId(boost::any_cast<std::string>(value));
				_type = &Type::singleton<ContentId>();
			}
			return genericConvert<ContentId>();
		}
	}

	// Deselects an object that has been moved out of this game tree.
	void Selection::onEvent(const Instance* source, AncestorChanged event)
	{
		const Instance* sourceRoot = source->getParent() != NULL ? source->getParent()->getRootAncestor() : source;

		if (sourceRoot != getRootAncestor())
		{
			removeFromSelection(source);
		}
	}
}

boost::shared_ptr<RBX::Instance> RBX::Selection::front() const
{
	return selection->size() > 0 ? *selection->begin() : boost::shared_ptr<Instance>();
}

typedef std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator SelectionIterator;

SelectionIterator RBX::Selection::begin() const
{
	return selection->begin();
}

SelectionIterator RBX::Selection::end() const
{
	return selection->end();
}

namespace RBX
{
	Selection::~Selection() {}

	// Notifies filtered selections and listeners that an object was selected.
	void Selection::raiseAdded(boost::shared_ptr<Instance> instance)
	{
		SelectionChanged event(instance, boost::shared_ptr<Instance>());

		for (std::vector<ISelectionBase*>::iterator iter = filteredSelections.begin(); iter != filteredSelections.end();
		    iter++)
		{
			(*iter)->onSelectionChanged(event);
		}

		Notifier<Selection, SelectionChanged>::raise(event);
	}

	// Appends an object to the selection if absent and watches its ancestry.
	void Selection::addToSelection(Instance* instance)
	{
		boost::shared_ptr<Instance> shared = shared_from(instance);
		RBXASSERT(instance);

		boost::shared_ptr<std::vector<boost::shared_ptr<Instance> > > sel = selection.write();

		std::vector<boost::shared_ptr<Instance> >::iterator found = std::find(sel->begin(), sel->end(), shared);

		if (found == sel->end())
		{
			sel->push_back(shared);
			instance->Notifier<Instance, AncestorChanged>::addListener(this);
			raiseAdded(shared);
		}
	}

	// Removes every selected object, notifying for each.
	void Selection::clearSelection()
	{
		while (selection->size() > 0)
		{
			boost::shared_ptr<Instance> instance = selection->back();
			selection.write()->pop_back();

			instance->Notifier<Instance, AncestorChanged>::removeListener(this);
			raiseRemoved(instance);
		}
	}

	// Replaces the selection with a single object.
	void Selection::setSelection(Instance* instance)
	{
		boost::shared_ptr<Instance> inst = shared_from(instance);

		while (selection->size() > 0)
		{
			boost::shared_ptr<Instance> item = selection->back();

			if (item == inst)
			{
				if (selection->size() == 1)
					return;

				boost::shared_ptr<std::vector<boost::shared_ptr<Instance> > > sel = selection.write();
				sel->back() = sel->front();
				sel->front() = item;
			}
			else
			{
				selection.write()->pop_back();
				item->Notifier<Instance, AncestorChanged>::removeListener(this);
				raiseRemoved(item);
			}
		}

		if (inst)
		{
			selection.write()->push_back(inst);
			instance->Notifier<Instance, AncestorChanged>::addListener(this);
			raiseAdded(inst);
		}
	}

	// Notifies filtered selections and listeners that an object was deselected.
	void Selection::raiseRemoved(boost::shared_ptr<Instance> source)
	{
		SelectionChanged event(boost::shared_ptr<Instance>(), source);

		for (std::vector<ISelectionBase*>::iterator iter = filteredSelections.begin(); iter != filteredSelections.end();
		    iter++)
		{
			(*iter)->onSelectionChanged(event);
		}

		Notifier<Selection, SelectionChanged>::raise(event);
	}

	// Removes one object from the selection and stops watching it.
	void Selection::removeFromSelection(const Instance* instance)
	{
		RBXASSERT(instance);

		boost::shared_ptr<std::vector<boost::shared_ptr<Instance> > > sel = selection.write();

		std::vector<boost::shared_ptr<Instance> >::iterator found =
		    std::find(sel->begin(), sel->end(), shared_from(instance));

		if (found != sel->end())
		{
			boost::shared_ptr<Instance> nonConst = *found;

			sel->erase(found);
			instance->Notifier<Instance, AncestorChanged>::removeListener(this);
			raiseRemoved(nonConst);
		}
	}

	Selection::Selection() : selection(std::vector<boost::shared_ptr<Instance> >())
	{
		setName("Selection");
	}

	char sControllerService[] = "ControllerService";

	ControllerService::ControllerService()
	    : playerController(NULL),
	      hardwareDevice(NULL),
	      keyboardPrimaryController(new KeyboardPrimaryController(this)),
	      keyboardSecondaryController(new KeyboardSecondaryController(this)),
	      nullController(new NullController)
	{
	}

	// Returns the controller of the requested type, creating player and AI ones.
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

	inline bool UserInputBase::altKeyDown() const
	{
		return keyDown(SDLK_RALT) || keyDown(SDLK_LALT);
	}

	// Returns the value of a control input from the primary keyboard bindings.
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

		if (hardware->altKeyDown())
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

	// Returns the value of a control input from the secondary keyboard bindings.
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

		if (hardware->altKeyDown())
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

	// Zeroes the input buffer apart from the constant input.
	AIController::AIController(const PVInstance* controlledInstance)
	    : SteppingController(controlledInstance), retargetTime(0.0f)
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

	// Sets track inputs to turn toward and drive at the target point.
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

	// Returns the target's position relative to the controlled object.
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

	// Every few seconds, picks a new target for the AI.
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
			const PVInstance* current = dynamic_cast<const PVInstance*>((*pvRoot->children)[i].get());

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

	// Chases the target if there is one, otherwise spins in place.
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

	// Updates the flee AI so it steers directly away from its target.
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
	    : SteppingController(_controlledInstance), controllerService(shared_from(_controllerService)), stepsRotating(0)
	{
	}

	const UserInputBase* PlayerController::getHardwareDevice() const
	{
		return controllerService.expired() ? NULL : controllerService.lock()->getHardwareDevice();
	}

	// Turns keyboard state into character walking, jumping and camera panning.
	void PlayerController::onEvent(const RunService*, Heartbeat event)
	{
		const UserInputBase* hardware = getHardwareDevice();
		Humanoid* humanoid = 0;
		const PVInstance* controlled = controlledInstance.lock().get();
		ModelInstance* character = Network::Players::findLocalCharacter(controlled);
		if (controlled == character)
			humanoid = Humanoid::modelIsCharacter(character);
		Workspace* workspace = ServiceProvider::find<Workspace>(character);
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
			else if (keys.anyASDW())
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
			hardware->altKeyDown();
		}
	}

// INFERRED: std::allocator<void> (boost default).

	// Returns the surface and part under the mouse.
	Surface* MouseCommand::getSurface(const UIEvent& uiEvent, PartInstance*& part, int& surfaceId)
	{
		part = getPart(uiEvent, 0);
		if (part)
		{
			G3D::Ray ray = getUnitMouseRay(uiEvent);
			Surface* surface = part->getSurface(ray, surfaceId);
			if (surface)
				return surface;
		}
		return 0;
	}

	MouseCommand::MouseCommand(Workspace* workspace) : workspace(workspace), capturedMouse(false) {}

	MouseCommand::~MouseCommand() {}

	TextureId MouseCommand::getCursorId() const
	{
		return TextureId::fromAssets("Textures\\" + getCursorName() + ".png");
	}

	// Casts a long ray and returns the first part hit, skipping ignored primitives.
	PartInstance* MouseCommand::getMousePart(const G3D::Ray& unitRay, const ContactManager& contactManager,
	    const std::vector<const Primitive*>& ignore, const HitTestFilter* filter, G3D::Vector3& hitPoint,
	    float maxSearchGrid)
	{
		RBXASSERT(G3D::fuzzyEq(unitRay.direction.squaredMagnitude(), 1.0f));

		G3D::Ray searchRay = G3D::Ray::fromOriginAndDirection(
		    unitRay.origin, unitRay.direction * 2048.0f); // MouseCommand::getSearchRay inline
		Primitive* primitive = contactManager.getHit(searchRay, &ignore, filter, hitPoint);

		return primitive ? PartInstance::fromPrimitive(primitive) : NULL;
	}

	// Same pick with a single ignored primitive.
	PartInstance* MouseCommand::getMousePart(const G3D::Ray& unitRay, const ContactManager& contactManager,
	    const Primitive* ignore, const HitTestFilter* filter, G3D::Vector3& hitPoint, float maxSearchGrid)
	{
		std::vector<const Primitive*> ignorePrims;
		ignorePrims.push_back(ignore);

		return getMousePart(unitRay, contactManager, ignorePrims, filter, hitPoint, maxSearchGrid);
	}

	G3D::Ray MouseCommand::getSearchRay(const G3D::Ray& unitRay)
	{
		return G3D::Ray::fromOriginAndDirection(unitRay.origin, unitRay.direction * 2048.0f);
	}

	G3D::Ray MouseCommand::getSearchRay(const UIEvent& uiEvent, ICameraOwner* _workspace)
	{
		G3D::Ray unitRay = getUnitMouseRay(uiEvent, _workspace);
		return getSearchRay(unitRay);
	}

	G3D::Ray MouseCommand::getSearchRay(const UIEvent& uiEvent) const
	{
		return getSearchRay(uiEvent, workspace);
	}

	G3D::Ray MouseCommand::getUnitMouseRay(const UIEvent& uiEvent, ICameraOwner* _workspace)
	{
		return _workspace->getGCamera().worldRay(uiEvent.mousePosition.x, uiEvent.mousePosition.y,
		    G3D::Rect2D::xyxy(0.0f, 0.0f, uiEvent.windowSize.x, uiEvent.windowSize.y));
	}

	G3D::Ray MouseCommand::getUnitMouseRay(const UIEvent& uiEvent) const
	{
		return getUnitMouseRay(uiEvent, workspace);
	}

	// Picks the part under the mouse, ignoring camera and character parts.
	PartInstance* MouseCommand::getPart(const UIEvent& uiEvent, const HitTestFilter* filter, G3D::Vector3& hitWorld)
	{
		G3D::Ray unitRay = getUnitMouseRay(uiEvent);
		ContactManager& contactManager = workspace->getWorld()->getContactManager();

		std::vector<const Primitive*> ignorePrims;
		static_cast<ICameraOwner*>(workspace)->getCameraIgnorePrimitives(ignorePrims);

		if (Camera* camera = workspace->getCamera())
		{
			if (ICharacterSubject* subject = dynamic_cast<ICharacterSubject*>(camera->getCameraSubject()))
			{
				subject->getCameraIgnorePrimitives(ignorePrims);
			}
		}

		PartInstance* part = getMousePart(unitRay, contactManager, ignorePrims, filter, hitWorld, 2048.0f);

		if (!part)
			hitWorld = unitRay.origin + unitRay.direction * 10000.0f;

		return part;
	}

	PartInstance* MouseCommand::getUnlockedPart(const UIEvent& uiEvent, G3D::Vector3& hitWorld)
	{
		Unlocked filter;
		return getPart(uiEvent, &filter, hitWorld);
	}

	PartInstance* MouseCommand::getPartByLocalCharacter(const UIEvent& uiEvent, G3D::Vector3& hitWorld)
	{
		PartByLocalCharacter filter(workspace);
		return getPart(uiEvent, &filter, hitWorld);
	}

	// Climbs to the highest selectable ancestor below Workspace.
	Instance* MouseCommand::getTopSelectable3d(PartInstance* part)
	{
		Instance* current = part;
		Instance* top = part;

		while (!dynamic_cast<Workspace*>(current->getParent()))
		{
			current = current->getParent();
			if (dynamic_cast<ISelectable3d*>(current))
				top = current;
		}

		return top;
	}

	G3D::Vector3 MouseCommand::ignoreVector3;

	void MouseCommand::capture()
	{
		capturedMouse = true;
	}

	UnlockedPartByLocalCharacter::UnlockedPartByLocalCharacter(Instance* root) : PartByLocalCharacter(root) {}

	PartInstance* MouseCommand::getUnlockedPartByLocalCharacter(const UIEvent& event, G3D::Vector3& hitWorld)
	{
		UnlockedPartByLocalCharacter filter(workspace);
		return getPart(event, &filter, hitWorld);
	}

	// Returns the distance from the local character's head to a point.
	float MouseCommand::distanceFromCharacter(const G3D::Vector3& point) const
	{
		PartInstance* head = Humanoid::getLocalHeadFromContext(workspace);
		if (head)
			return (head->getCoordinateFrame().translation - point).magnitude();
		return 0.0f;
	}

	bool MouseCommand::characterCanReach(const G3D::Vector3& point) const
	{
		return Humanoid::getLocalHeadFromContext(workspace) && distanceFromCharacter(point) < 60.0;
	}

	IEquipable::IEquipable() : workspace(NULL) {}

	IEquipable::~IEquipable() {}

	// Places the item at the attachment point and welds it to the body part.
	void IEquipable::buildWeld(PartInstance* humanoidPart, PartInstance* gadgetPart,
	    const G3D::CoordinateFrame& humanoidCoord, const G3D::CoordinateFrame& gadgetCoord, const std::string& name)
	{
		G3D::CoordinateFrame attachmentCoordWorld = humanoidPart->getCoordinateFrame() * humanoidCoord;
		G3D::CoordinateFrame gadgetCoordWorld = attachmentCoordWorld * gadgetCoord.inverse();

		gadgetPart->setCoordinateFrame(gadgetCoordWorld);

		weld = Creatable<Instance>::create<Weld>();

		weld->setName(name);
		weld->setPart0(humanoidPart);
		weld->setPart1(gadgetPart);
		weld->setC0(humanoidCoord);
		weld->setC1(gadgetCoord);
		weld->setParent(humanoidPart);
	}

	void collectPrimitives(const Instance* object, std::vector<Primitive*>& output);

	bool ModelInstance::askSetParent(const Instance* instance) const
	{
		return dynamic_cast<const ModelInstance*>(instance) != NULL;
	}

	// Collects the model's primitives, plus the character's, for the camera to ignore.
	void ModelInstance::getCameraIgnorePrimitives(std::vector<const Primitive*>& primitives)
	{
		collectPrimitives(this, reinterpret_cast<std::vector<Primitive*>&>(primitives));
		if (Humanoid* humanoid = Humanoid::modelIsCharacter(this))
			static_cast<ICharacterSubject*>(humanoid)->getIgnorePrims(primitives);
	}

	// Returns how high above the primary part a flag should float.
	float ModelInstance::computeFlagHeight() const
	{
		float answer = 6.0f;

		if (primaryPart)
		{
			float primaryPartY = primaryPart->getExtentsWorld().max().y;
			answer = (getExtentsWorld().max().y - primaryPartY) + 6.0f;
		}

		return answer;
	}

	// Reorients the model so its front faces the given direction.
	void ModelInstance::setFrontAndTop(const G3D::Vector3& lookVector)
	{
		if (primaryPart)
		{
			G3D::CoordinateFrame lookFrame;
			lookFrame.lookAt(lookVector);
			modelInPrimary = G3D::CoordinateFrame(
			    primaryPart->getCoordinateFrame().rotation.transpose() * lookFrame.rotation, G3D::Vector3::zero());
			LocalGridExtents.setDirty();
			WorldGridExtents.setDirty();
			FlagHeight.setDirty();
		}
	}
}

static bool physicalCharacterHacked = false;

namespace RBX
{
	char sModel[] = "Model";

	Reflection::PropDescriptor<ModelInstance, G3D::CoordinateFrame> desc_ModelInPrimary("ModelInPrimary", "Data",
	    &ModelInstance::getModelInPrimary, &ModelInstance::setModelInPrimary,
	    Reflection::PropertyDescriptor::STREAMING);
	Reflection::RefPropDescriptor<ModelInstance, PartInstance> primaryPartProp("PrimaryPart", "Data",
	    &ModelInstance::getPrimaryPartInternal, &ModelInstance::setPrimaryPart,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundFuncDesc<ModelInstance, void(), 0> desc_breakJoints(
	    &ModelInstance::breakJoints, "BreakJoints", Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<ModelInstance, void(), 0> desc_makeJoints(
	    &ModelInstance::makeJoints, "MakeJoints", Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<ModelInstance, void(G3D::Vector3), 1> model_moveFunctionOld(
	    &PVInstance::moveToPoint, "move", "location", Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<ModelInstance, void(G3D::Vector3), 1> model_moveFunction(
	    &PVInstance::moveToPoint, "MoveTo", "location", Reflection::FunctionDescriptor::NeedTrustedCaller);

	bool ModelInstance::showModelCoord = false;

	// Constructs a Model and registers PhysicalCharacter as an alias class name.
	ModelInstance::ModelInstance()
	    : Base("Model"),
	      modelInPrimary(),
	      primaryPart(NULL),
	      FlagHeight(this, &ModelInstance::computeFlagHeight),
	      LocalGridExtents(this, &ModelInstance::computeLocalGridExtents),
	      WorldGridExtents(this, &ModelInstance::computeWorldGridExtents)
	{
		if (!physicalCharacterHacked)
		{
			const Name& name = Name::declare("PhysicalCharacter", -1);
			AbstractFactoryProduct<Instance>::getCreators()[&name] = &getCreator();
			physicalCharacterHacked = true;
		}
	}

	ModelInstance::~ModelInstance()
	{
	}

	// Marks cached extents and flag height stale.
	void ModelInstance::dirtyAll() const
	{
		LocalGridExtents.setDirty();
		WorldGridExtents.setDirty();
		FlagHeight.setDirty();
	}

	void ModelInstance::onExtentsChanged() const
	{
		dirtyAll();
		PVInstance::onExtentsChanged();
	}

	// Updates extents and adopts a pending primary part when it arrives.
	void ModelInstance::onDescendentAdded(Instance* instance)
	{
		PVInstance::onDescendentAdded(instance);
		dirtyAll();

		if (instance == candidatePrimaryPart.get())
		{
			candidatePrimaryPart.reset();
			updatePrimaryPart(static_cast<PartInstance*>(instance));
		}

		shouldRenderSetDirty();
	}

	// Forgets a removed primary part and marks caches stale.
	void ModelInstance::onDescendentRemoving(const boost::shared_ptr<Instance>& instance)
	{
		if (primaryPart == instance.get())
			primaryPart = NULL;

		if (candidatePrimaryPart == instance)
			candidatePrimaryPart.reset();

		dirtyAll();
		shouldRenderSetDirty();
		PVInstance::onDescendentRemoving(instance);
	}

	void ModelInstance::onChildAdded(Instance* child)
	{
		if (IModelModifier* modifier = dynamic_cast<IModelModifier*>(child))
			modifiers.push_back(modifier);
	}

	void ModelInstance::onChildRemoving(Instance* child)
	{
		if (IModelModifier* modifier = dynamic_cast<IModelModifier*>(child))
			modifiers.erase(std::find(modifiers.begin(), modifiers.end(), modifier));
	}

	// Returns the primary part's primitive, or null.
	const Primitive* ModelInstance::getBiggestPrimitive() const
	{
		const PartInstance* part = getPrimaryPartConst();
		if (part)
			return part->getPrimitive();

		return NULL;
	}

	// Changes the primary part while keeping the model's orientation.
	void ModelInstance::updatePrimaryPart(PartInstance* set) const
	{
		if (primaryPart == set)
		{
		}
		else if (set)
		{
			if (primaryPart)
			{
				G3D::Matrix3 oldMe = getLocation().rotation;
				modelInPrimary = G3D::CoordinateFrame(
				    primaryPart->getCoordinateFrame().rotation.transpose() * oldMe, G3D::Vector3::zero());
				primaryPart = set;
			}
			else
			{
				modelInPrimary = G3D::CoordinateFrame();
				primaryPart = set;
			}
		}
		else
		{
			modelInPrimary = G3D::CoordinateFrame();
			primaryPart = NULL;
		}
	}

	// Sets the primary part now, or remembers it until it becomes a descendant.
	void ModelInstance::setPrimaryPart(PartInstance* set)
	{
		if (!set || set->isDescendentOf(this))
		{
			candidatePrimaryPart.reset();
			updatePrimaryPart(set);
		}
		else
		{
			candidatePrimaryPart = shared_from(set);

			if (primaryPart)
			{
				modelInPrimary = G3D::CoordinateFrame();
				primaryPart = NULL;
			}
		}

		raisePropertyChanged(primaryPartProp);
	}

	// Joins a part to its neighbours, or does so for each child of a model.
	static void makeJ(Instance* instance)
	{
		PartInstance* partInstance = dynamic_cast<PartInstance*>(instance);
		if (partInstance)
		{
			partInstance->join();
		}
		else
		{
			ModelInstance* modelInstance = dynamic_cast<ModelInstance*>(instance);
			if (modelInstance)
				modelInstance->for_eachChild(makeJ);
		}
	}

	void ModelInstance::makeJoints()
	{
		for_eachChild(makeJ);
	}

	// Destroys the joints of a part, or of every child of a model.
	static void breakJ(Instance* instance)
	{
		PartInstance* partInstance = dynamic_cast<PartInstance*>(instance);
		if (partInstance)
		{
			partInstance->destroyJoints();
		}
		else
		{
			ModelInstance* modelInstance = dynamic_cast<ModelInstance*>(instance);
			if (modelInstance)
				modelInstance->for_eachChild(breakJ);
		}
	}

	void ModelInstance::breakJoints()
	{
		for_eachChild(breakJ);
	}

	// Returns the footprint area of the extents on the XZ plane.
	// INFERRED: Extents::areaXZ is inline (00584192..0058419d), x extent then z extent.
	inline float Extents::areaXZ() const
	{
		G3D::Vector3 size = high - low;
		return size.x * size.z;
	}

	// Returns the chosen primary part, or else the child part with the largest footprint.
	PartInstance* ModelInstance::getPrimaryPartInternal() const
	{
		if (primaryPart)
			return primaryPart;

		float biggest = -1.0f;
		PartInstance* biggestPart = NULL;
		for (size_t i = 0; i < numChildren(); ++i)
		{
			const Instance* child = getChild(i);
			const PVInstance* pvChild = dynamic_cast<const PVInstance*>(child);
			if (pvChild)
			{
				const Primitive* primitive = pvChild->getBiggestPrimitive();
				if (primitive)
				{
					PartInstance* part = PartInstance::fromPrimitive(const_cast<Primitive*>(primitive));
					float area = part->getExtentsWorld().areaXZ();
					if (area > biggest)
					{
						biggest = area;
						biggestPart = part;
					}
				}
			}
		}

		updatePrimaryPart(biggestPart);
		return biggestPart;
	}

	// Unions all part extents in the model's own frame.
	Extents ModelInstance::computeLocalGridExtents() const
	{
		std::vector<Primitive*> primitives;
		collectPrimitives(this, primitives);

		Extents answer = Extents::negativeInfiniteExtents();

		for (size_t i = 0; i < primitives.size(); i++)
		{
			Primitive* primitive = primitives[i];
			Extents localExtents = primitive->getExtentsLocal();
			Extents childExtentsInMe = localExtents.express(primitive->getCoordinateFrame(), getLocation());
			answer.unionWith(childExtentsInMe);
		}

		return primitives.size() > 0 ? answer : Extents::zero();
	}

	Extents ModelInstance::computeWorldGridExtents() const
	{
		return LocalGridExtents.getValue().express(getLocation(), G3D::CoordinateFrame());
	}

	// Applies an old style stored offset down the child hierarchy.
	void ModelInstance::legacyTraverseState(const G3D::CoordinateFrame& parentState)
	{
		if (children)
		{
			int count = (int)children->size();
			if (count > 0)
			{
				G3D::CoordinateFrame myState = parentState * (*legacyOffset);
				for (int i = 0; i < count; ++i)
				{
					Instance* child = getChild(i);
					PVInstance* pvChild = dynamic_cast<PVInstance*>(child);
					if (pvChild)
						pvChild->legacyTraverseState(myState);
				}
			}
		}
	}

	// Returns the model's frame from its primary part, or identity.
	const G3D::CoordinateFrame ModelInstance::getLocation() const
	{
		if (getPrimaryPartConst())
		{
			G3D::CoordinateFrame cf = primaryPart->getCoordinateFrame();
			return G3D::CoordinateFrame(cf.rotation * modelInPrimary.rotation, cf.translation);
		}

		return G3D::CoordinateFrame();
	}

	// Returns true if the ray hits any child.
	bool ModelInstance::hitTest(const G3D::Ray& worldRay, G3D::Vector3& worldHitPoint)
	{
		for (size_t i = 0; i < numChildren(); ++i)
		{
			Instance* child = getChild(i);
			PVInstance* pvChild = dynamic_cast<PVInstance*>(child);
			if (pvChild)
			{
				if (pvChild->hitTest(worldRay, worldHitPoint))
					return true;
			}
		}

		return false;
	}

	bool ModelInstance::shouldRender3dAdorn() const
	{
		return isTopLevelPVInstance() && showModelCoord;
	}

	// Draws the model's axes if enabled on a top level model.
	void ModelInstance::render3dAdorn(Adorn* adorn)
	{
		if (isTopLevelPVInstance())
		{
			if (showModelCoord)
				renderCoordinateFrame(adorn);
		}
	}

	// Draws a selection box around the model.
	void ModelInstance::render3dSelect(Adorn* adorn, SelectState selectState)
	{
		Extents localExtents = getExtentsLocal();
		G3D::CoordinateFrame location = getLocation();
		location.translation = location.pointToWorldSpace(localExtents.center());

		Part part(Part::BLOCK_PART, localExtents.size(), G3D::Color3::white(), location);
		Draw::selectionBox(part, adorn, selectState);
	}

	// Passes camera closeness on to child camera subjects.
	void ModelInstance::onCameraNear(float distance)
	{
		for (size_t i = 0; i < numChildren(); ++i)
		{
			Instance* child = getChild(i);
			ICameraSubject* cameraSubject = dynamic_cast<ICameraSubject*>(child);
			if (cameraSubject)
				cameraSubject->onCameraNear(distance);
		}
	}

	char sModelSetFrontTool[] = "ModelSetFront";

	const std::string ModelSetFrontTool::getCursorName() const
	{
		return "DirectionCursor";
	}

	MouseCommand* ModelSetFrontTool::isSticky() const
	{
		return NULL;
	}

	// Offsets a part by a delta, snapping it to the 0.1 grid if it is aligned.
	void DragUtilities::moveAndClean(PartInstance* part, const G3D::Vector3& pos)
	{
		G3D::CoordinateFrame frame = part->getCoordinateFrame();
		frame.translation += pos;
		if (part->aligned())
		{
			frame = Math::snapToGrid(frame, 0.1f);
		}
		part->setCoordinateFrame(frame);
	}

	// Collects the primitives of the parts still in the workspace and returns their world.
	World* DragUtilities::partsToPrimitives(
	    const std::vector<boost::weak_ptr<PartInstance> >& parts, G3D::Array<Primitive*>& primitives)
	{
		World* answer = NULL;

		for (size_t i = 0; i < parts.size(); i++)
		{
			boost::shared_ptr<PartInstance> part = parts[i].lock();
			if (PartInstance::nonNullInWorkspace(part))
			{
				primitives.append(part->getPrimitive());
				if (!answer)
					answer = Workspace::getMyWorldFast(part.get());
			}
		}

		return answer;
	}

	// Joins each live part to its neighbours.
	void DragUtilities::join(const std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		for (size_t i = 0; i < parts.size(); i++)
		{
			boost::shared_ptr<PartInstance> part = parts[i].lock();
			if (PartInstance::nonNullInWorkspace(part))
				part->join();
		}
	}

	// Returns true if any of the parts is still in the workspace.
	bool DragUtilities::anyPartAlive(const std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		for (size_t i = 0; i < parts.size(); i++)
		{
			if (PartInstance::nonNullInWorkspace(parts[i].lock()))
				return true;
		}
		return false;
	}

	// Returns the combined bounding extents of the parts.
	Extents DragUtilities::computeExtents(const std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		G3D::Array<Primitive*> primitives;

		partsToPrimitives(parts, primitives);
		return Dragger::computeExtents(primitives);
	}

	// Breaks joints to parts outside the set and marks every live part as being dragged.
	void DragUtilities::unJoinAndSetDragging(const std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		unJoinFromOutsiders(parts);

		for (unsigned int i = 0; i < parts.size(); i++)
		{
			boost::shared_ptr<PartInstance> part = parts[i].lock();

			if (PartInstance::nonNullInWorkspace(part))
				part->setDragging(true);
		}
	}

	// Creates joints between the dragged parts and the rest of the world.
	void DragUtilities::joinToOutsiders(const std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		G3D::Array<Primitive*> primitives;
		World* world = partsToPrimitives(parts, primitives);

		if (world)
			world->createJointsToWorld(primitives);
	}

	// Joins the parts to their surroundings and clears their dragging flag.
	void DragUtilities::joinAndStopDragging(const std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		joinToOutsiders(parts);

		for (size_t i = 0; i < parts.size(); i++)
		{
			boost::shared_ptr<PartInstance> part = parts[i].lock();
			if (PartInstance::nonNullInWorkspace(part))
			{
				part->setDragging(false);
				if (parts.size() == 1)
				{
					part->setLinearVelocity(G3D::Vector3::zero());
					part->setRotationalVelocity(G3D::Vector3::zero());
				}
			}
		}
	}

	// Breaks joints between the given parts and the rest of the world.
	void DragUtilities::unJoinFromOutsiders(const std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		G3D::Array<Primitive*> primitives;
		World* world = partsToPrimitives(parts, primitives);

		if (world)
			world->destroyJointsToWorld(primitives);
	}

	// Snaps an aligned part's frame to a tenth-stud grid if it has drifted.
	void DragUtilities::clean(PartInstance* part)
	{
		if (part->aligned())
		{
			const G3D::CoordinateFrame& coord = part->getCoordinateFrame();
			G3D::CoordinateFrame snapped = Math::snapToGrid(coord, 0.1f);

			if (snapped != coord)
			{
				part->setCoordinateFrame(snapped);
			}
		}
	}

	// Grid-snaps every part in the list that still exists.
	void DragUtilities::clean(const std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		for (unsigned int i = 0; i < parts.size(); i++)
		{
			boost::shared_ptr<PartInstance> part = parts[i].lock();

			if (part)
			{
				clean(part.get());
			}
		}
	}

	// Moves parts so their placement relative to one frame is kept relative to another.
	void DragUtilities::move(
	    const std::vector<boost::weak_ptr<PartInstance> >& parts, G3D::CoordinateFrame from, G3D::CoordinateFrame to)
	{
		for (unsigned int i = 0; i < parts.size(); i++)
		{
			boost::shared_ptr<PartInstance> part = parts[i].lock();

			if (part)
			{
				G3D::CoordinateFrame meInFrom = from.toObjectSpace(part->getCoordinateFrame());
				Math::orthonormalizeIfNecessary(meInFrom.rotation);
				part->setCoordinateFrame(to * meInFrom);
			}
		}
	}

	// Gathers the primitives of all parts in an instance tree.
	void collectPrimitives(const Instance* object, std::vector<Primitive*>& output)
	{
		if (const PartInstance* part = dynamic_cast<const PartInstance*>(object))
			output.push_back(const_cast<Primitive*>(part->getPrimitive()));
		for (size_t i = 0; i < object->numChildren(); ++i)
			collectPrimitives(object->getChild(i), output);
	}

	void DragUtilities::getPrimitives(const Instance* object, std::vector<Primitive*>& output)
	{
		collectPrimitives(object, output);
	}

	// Computes the world bounding box around a set of primitives.
	Extents Dragger::computeExtents(const std::vector<Primitive*>& primitives)
	{
		Extents result = Extents::negativeInfiniteExtents();
		for (unsigned i = 0; i < primitives.size(); ++i)
		{
			Primitive* primitive = primitives[i];
			G3D::Vector3 half = primitive->getGeometry()->getGridSize() * 0.5f;
			Extents world = Extents(-half, half).toWorldSpace(primitive->getCoordinateFrame());
			result.unionWith(world);
		}
		return result;
	}

	void DragUtilities::pvsToParts(const std::vector<PVInstance*>& pvInstances,
	    std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		for (unsigned int i = 0; i < pvInstances.size(); ++i)
			PartInstance::findParts(pvInstances[i], parts);
	}

	void DragUtilities::instancesToParts(const std::vector<Instance*>& instances,
	    std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		for (unsigned int i = 0; i < instances.size(); ++i)
			PartInstance::findParts(instances[i], parts);
	}

	// Moves primitives along a line only as far as they stay clear, returning the move made.
	G3D::Vector3 Dragger::safeMoveAlongLine(
	    const G3D::Array<Primitive*>& primitives, const G3D::Vector3& delta, ContactManager& contactManager)
	{
		if (primitives.size() == 0)
			return G3D::Vector3::zero();
		G3D::Vector3 result(G3D::Vector3::zero());
		if (delta != G3D::Vector3::zero())
			safePlaceAlongLine(primitives, G3D::Vector3::zero(), delta, result, contactManager);
		return result;
	}

	// Moves primitives toward a goal in grid steps and records the position reached.
	void Dragger::movePrimitivesGoal(
	    const G3D::Array<Primitive*>& primitives, const G3D::Vector3& goal, G3D::Vector3& previous)
	{
		G3D::Vector3 difference = goal - previous;
		G3D::Vector3 movement = Math::toGrid(difference, dragSnap());
		if (movement != G3D::Vector3::zero())
		{
			movePrimitives(primitives, movement);
			previous = goal;
		}
	}

	// Searches between start and end for the farthest position that does not collide.
	void Dragger::safePlaceAlongLine(const G3D::Array<Primitive*>& primitives, const G3D::Vector3& start,
	    const G3D::Vector3& end, G3D::Vector3& result, ContactManager& manager)
	{
		movePrimitivesGoal(primitives, end, result);
		if (!intersectingWorldOrOthers(primitives, manager))
			return;
		G3D::Vector3 average = (start + end) * 0.51f;
		G3D::Vector3 midpoint = Math::toGrid(average, dragSnap());
		movePrimitivesGoal(primitives, midpoint, result);
		bool intersecting = intersectingWorldOrOthers(primitives, manager);
		if (midpoint == end)
		{
			if (intersecting)
				movePrimitivesGoal(primitives, start, result);
		}
		else if (intersecting)
			safePlaceAlongLine(primitives, start, midpoint, result, manager);
		else
			safePlaceAlongLine(primitives, midpoint, end, result, manager);
	}

	G3D::Vector3 Dragger::toGrid(const G3D::Vector3& v)
	{
		return Math::toGrid(v, dragSnap());
	}

	// Moves every primitive's part by the given offset.
	void Dragger::movePrimitives(const G3D::Array<Primitive*>& primitives, const G3D::Vector3& delta)
	{
		if (delta != G3D::Vector3::zero())
		{
			for (int i = 0; i < primitives.size(); ++i)
			{
				Primitive* primitive = primitives[i];
				PartInstance* part = PartInstance::fromPrimitive(primitive);
				DragUtilities::moveAndClean(part, delta);
			}
		}
	}

	// Returns the world-space bounding box covering all the primitives.
	Extents Dragger::computeExtents(const G3D::Array<Primitive*>& primitives)
	{
		Extents result = Extents::negativeInfiniteExtents();
		for (int i = 0; i < primitives.size(); ++i)
		{
			Primitive* primitive = primitives[i];
			G3D::Vector3 half = primitive->getGeometry()->getGridSize() * 0.5f;
			Extents world = Extents(-half, half).toWorldSpace(primitive->getCoordinateFrame());
			result.unionWith(world);
		}
		return result;
	}

	__declspec(noinline) bool Dragger::intersectingWorldOrOthers(
	    const G3D::Array<Primitive*>& primitives, ContactManager& contactManager)
	{
		Extents group = computeExtents(primitives);
		return group.min().y < -0.01f || contactManager.intersectingOthers(primitives, 0.01f);
	}

	void Dragger::movePrimitivesDelta(
	    const G3D::Array<Primitive*>& primitives, const G3D::Vector3& delta, G3D::Vector3& movedSoFar)
	{
		movePrimitives(primitives, delta);
		movedSoFar = toGrid(movedSoFar + delta);
	}

	// Raises primitives in small steps until they stop intersecting.
	void Dragger::searchUpFine(
	    const G3D::Array<Primitive*>& primitives, G3D::Vector3& movedSoFar, ContactManager& contactManager)
	{
		movePrimitivesDelta(primitives, G3D::Vector3(0.0f, 0.1f, 0.0f), movedSoFar);
		while (!Math::isNanInfDenormVector3(movedSoFar) && intersectingWorldOrOthers(primitives, contactManager))
		{
			movePrimitivesDelta(primitives, G3D::Vector3(0.0f, 0.1f, 0.0f), movedSoFar);
		}
	}

	// Lowers primitives in small steps until they touch something, then backs up.
	void Dragger::searchDownFine(
	    const G3D::Array<Primitive*>& primitives, G3D::Vector3& movedSoFar, ContactManager& contactManager)
	{
		movePrimitivesDelta(primitives, G3D::Vector3(0.0f, -0.1f, 0.0f), movedSoFar);
		while (!Math::isNanInfDenormVector3(movedSoFar))
		{
			if (intersectingWorldOrOthers(primitives, contactManager))
			{
				searchUpFine(primitives, movedSoFar, contactManager);
				return;
			}
			movePrimitivesDelta(primitives, G3D::Vector3(0.0f, -0.1f, 0.0f), movedSoFar);
		}
	}

	// Raises primitives in large steps until clear, then settles back down finely.
	void Dragger::searchUpGross(
	    const G3D::Array<Primitive*>& primitives, G3D::Vector3& movedSoFar, ContactManager& contactManager)
	{
		movePrimitivesDelta(primitives, G3D::Vector3(0.0f, 1.2f, 0.0f), movedSoFar);
		while (!Math::isNanInfDenormVector3(movedSoFar))
		{
			if (!intersectingWorldOrOthers(primitives, contactManager))
			{
				searchDownFine(primitives, movedSoFar, contactManager);
				return;
			}
			movePrimitivesDelta(primitives, G3D::Vector3(0.0f, 1.2f, 0.0f), movedSoFar);
		}
	}

	// Lowers primitives in large steps until they hit something, then backs up finely.
	void Dragger::searchDownGross(
	    const G3D::Array<Primitive*>& primitives, G3D::Vector3& movedSoFar, ContactManager& contactManager)
	{
		movePrimitivesDelta(primitives, G3D::Vector3(0.0f, -1.2f, 0.0f), movedSoFar);
		while (!Math::isNanInfDenormVector3(movedSoFar))
		{
			if (intersectingWorldOrOthers(primitives, contactManager))
			{
				searchUpFine(primitives, movedSoFar, contactManager);
				return;
			}
			movePrimitivesDelta(primitives, G3D::Vector3(0.0f, -1.2f, 0.0f), movedSoFar);
		}
	}

	// Moves primitives and then drops or lifts them so they rest on whatever is below.
	G3D::Vector3 Dragger::safeMoveYDrop(
	    const G3D::Array<Primitive*>& primitives, const G3D::Vector3& tryMove, ContactManager& contactManager)
	{
		if (primitives.size() == 0)
		{
			return G3D::Vector3::zero();
		}

		G3D::Vector3 moved = tryMove - G3D::Vector3(0.0f, 1.2f, 0.0f);
		moved = Math::toGrid(moved, 0.1f);

		movePrimitives(primitives, moved);

		if (intersectingWorldOrOthers(primitives, contactManager))
			searchUpGross(primitives, moved, contactManager);
		else
			searchDownGross(primitives, moved, contactManager);

		return moved;
	}

	// Moves primitives by an offset and pushes them up if they end up intersecting.
	G3D::Vector3 Dragger::safeMoveNoDrop(
	    const G3D::Array<Primitive*>& primitives, const G3D::Vector3& tryMove, ContactManager& contactManager)
	{
		G3D::Vector3 movedSoFar(0.0f, 0.0f, 0.0f);

		if (primitives.size() == 0)
		{
			return G3D::Vector3::zero();
		}

		if (tryMove != G3D::Vector3::zero())
		{
			movePrimitives(primitives, tryMove);
			movedSoFar += tryMove;
		}

		if (intersectingWorldOrOthers(primitives, contactManager))
			searchUpGross(primitives, movedSoFar, contactManager);

		return movedSoFar;
	}

	void Dragger::safeRotate(
	    const G3D::Array<Primitive*>& primitives, const G3D::Matrix3& rotate, ContactManager& contactManager)
	{
		if (primitives.size() != 0)
		{
			G3D::Vector3 center = toGrid(computeExtents(primitives).center());

			G3D::CoordinateFrame centerCoord(center);
			G3D::CoordinateFrame rotationCoord(rotate, G3D::Vector3::zero());

			for (int i = 0; i < primitives.size(); i++)
			{
				Primitive* primitive = primitives[i];
				G3D::CoordinateFrame primInCenter = centerCoord.toObjectSpace(primitive->getCoordinateFrame());
				G3D::CoordinateFrame newPrimInCenter = rotationCoord * primInCenter;
				G3D::CoordinateFrame primInWorld = centerCoord * newPrimInCenter;
				PartInstance* part = PartInstance::fromPrimitive(primitive);
				part->setCoordinateFrame(primInWorld);
			}
		}
	}
}

#include "v8world/Controller.h"
#include "reflection/enumconverter.h"

#include <G3D/Vector3int16.h>
#include "v8kernel/Connector.h"
#include "v8world/Joint.h"
#include "v8world/World.h"
#include "v8world/SimJob.h"
#include "util/StlExtra.h"
#include "v8world/Assembly.h"
#include "v8kernel/Kernel.h"
namespace RBX
{
	Body* Body::worldBody;

	static boost::once_flag worldBodyFlag = BOOST_ONCE_INIT; // 0097bed8 (call_once flag of getWorldBody)

	Body::Body()
	    : leafBodyIndex(-1),
	      numConnectors(0),
	      unreadFlag(false),
	      root(NULL),
	      parent(NULL),
	      index(-1),
	      cofm(NULL),
	      simBody(NULL),
	      canThrottle(true),
	      link(NULL),
	      moment(
	          G3D::Matrix3::identity()), // 00614a1b calls 00513e20 Matrix3::identity (fld1 diagonal), not zero 00513dc0
	      mass(0.0f),
	      stateIndex(getNextStateIndex())
	{
		root = this;
		simBody = new SimBody(this);
	}

	Body* Body::calcRoot()
	{
		return parent ? parent->calcRoot() : this;
	}

	// Returns a new state index from a global counter that wraps back to 1.
	int Body::getNextStateIndex()
	{
		static int p = 1;
		if (++p == INT_MAX)
			p = 1;
		return p;
	}

	void Body::advanceStateIndex()
	{
		stateIndex = getNextStateIndex();
	}

	// Marks the centre of mass dirty, propagating up to the root's simulation body.
	void Body::makeCofmDirty()
	{
		if (!cofm || !cofm->getIsDirty())
		{
			if (getParent())
			{
				getParent()->makeCofmDirty();
			}
			else
			{
				if (simBody)
					simBody->makeDirty();
			}
			if (cofm)
				cofm->makeDirty();
		}
	}

	// Sets position and velocity of a root body and invalidates cached state.
	void Body::setPv(const PV& _pv)
	{
		if (!parent)
		{
			pv = _pv;
			if (simBody)
				simBody->makeDirty();
			advanceStateIndex();
		}
	}

	// Sets the velocity of a root body and invalidates cached state.
	void Body::setVelocity(const Velocity& worldVelocity)
	{
		if (!getParent())
		{
			pv.velocity = worldVelocity;
			advanceStateIndex();
			if (simBody)
				simBody->makeDirty();
		}
	}

	// Changes the mass and dirties the centre of mass.
	void Body::setMass(float _mass)
	{
		if (mass != _mass)
		{
			makeCofmDirty();
			mass = _mass;
		}
	}

	// Changes the moment of inertia and dirties the centre of mass.
	void Body::setMoment(const G3D::Matrix3& _momentInBody)
	{
		if (moment != _momentInBody)
		{
			makeCofmDirty();
			moment = _momentInBody;
		}
	}

	// Integrates one physics step, or just clears forces if the body is being throttled.
	void Body::step(bool throttling)
	{
		if (throttling && canThrottle)
		{
			simBody->resetAccumulators();
		}
		else
		{
			simBody->step();
			pv = cofm == NULL ? simBody->pv : simBody->getOwnerPV();
			advanceStateIndex();
		}
	}

	// Attaches the body to its parent with a fixed offset, dropping any link.
	void Body::setMeInParent(const G3D::CoordinateFrame& _meInParent)
	{
		if (link)
		{
			link->setBody(NULL);
			link = NULL;
		}
		if (getParent())
		{
			meInParent = _meInParent;
			makeCofmDirty();
			root->advanceStateIndex();
		}
	}

	// Attaches the body to its parent through a link.
	void Body::setMeInParent(Link* _link)
	{
		if (link && link != _link)
			link->setBody(NULL);
		if (getParent())
		{
			link = _link;
			link->setBody(this);
			makeCofmDirty();
			root->advanceStateIndex();
		}
	}

	void Body::setCoordinateFrame(const G3D::CoordinateFrame& worldCord)
	{
		setPv(PV(worldCord, getVelocity()));
	}

	G3D::Vector3 Body::getBranchCofmPos() const
	{
		return cofm ? getCoordinateFrame().pointToWorldSpace(cofm->getCofmInBody()) : getCoordinateFrame().translation;
	}

	G3D::CoordinateFrame Body::getBranchCofmCoordinateFrame() const
	{
		return G3D::CoordinateFrame(getPV().position.rotation, getBranchCofmPos());
	}

	// Sets the new root on this body and all its descendants.
	void Body::resetRoot(Body* newRoot)
	{
		root = newRoot;
		for (int i = 0; i < children.size(); i++)
			children[i]->resetRoot(newRoot);
	}

	G3D::Matrix3 Body::getIWorldAtPoint(const G3D::Vector3& point) const
	{
		return Math::getIWorldAtPoint(getPos(), point, getIWorld(), getMass());
	}

	G3D::Matrix3 Body::getBranchIWorldAtPoint(const G3D::Vector3& point) const
	{
		return Math::getIWorldAtPoint(getBranchCofmPos(), point, getBranchIWorld(), getBranchMass());
	}

	// Returns the body's rotational plus linear kinetic energy.
	float Body::kineticEnergy() const
	{
		// named result (the direct return schedules the matrix-row products differently)
		float calc = (pv.velocity.rotational.dot(getIWorld() * pv.velocity.rotational) +
		                 pv.velocity.linear.dot(pv.velocity.linear) * mass) /
		             2;
		return calc;
	}

	// Removes a child, freeing the composite mass object if none are left.
	void Body::onChildRemoved(Body* child)
	{
		children.fastRemove(child);
		if (numChildren() == 0)
		{
			delete cofm;
			cofm = NULL;
		}
		makeCofmDirty();
	}

	// Adds a child and creates the composite mass object if needed.
	void Body::onChildAdded(Body* child)
	{
		makeCofmDirty();
		children.fastAppend(child);
		if (!cofm)
			cofm = new Cofm(this);
	}

	// Moves the body under a new parent, updating roots, mass and simulation bodies.
	void Body::setParent(Body* newParent)
	{
		if (parent != newParent)
		{
			if (link)
			{
				link->setBody(NULL);
				link = NULL;
			}
			if (getParent())
			{
				parent->onChildRemoved(this);
			}
			else
			{
				delete simBody;
				simBody = NULL;
			}
			parent = newParent;
			if (newParent)
				newParent->onChildAdded(this);
			else
				simBody = new SimBody(this);
			Body* myRoot = getParent() ? getParent()->calcRoot() : this;
			myRoot->advanceStateIndex();
			resetRoot(myRoot);
		}
	}

	// Detaches from the parent and deletes the simulation body.
	Body::~Body()
	{
		if (parent)
			setParent(NULL);
		delete simBody;
		simBody = NULL;
	}

	void Body::initWorldBody()
	{
		worldBody = new Body();
	}

	Body* Body::getWorldBody()
	{
		boost::call_once(&initWorldBody, worldBodyFlag);
		return worldBody;
	}

	// Recomputes a child body's position and velocity from its parent when stale.
	void Body::updatePV() const
	{
		if (parent)
		{
			const Body* rootNow = root; // root read once per state-index read
			rootNow->updatePV();
			if (stateIndex != rootNow->stateIndex)
			{
				parent->updatePV();
				const G3D::CoordinateFrame& meInParentNow = link ? link->getChildInParent() : meInParent;
				recoveredPVLocalFrame(parent->getPV(), meInParentNow, pv);
				const Body* rootAfter = root;
				rootAfter->updatePV();
				stateIndex = rootAfter->stateIndex;
			}
		}
	}

	namespace Reflection
	{
		// Registers the names of the controller input type enum values.
		template<>
		EnumDesc<Controller::InputType>::EnumDesc() : EnumDescriptor("InputType", typeid(Controller::InputType))
		{
			addPair(Controller::NO_INPUT, "NoInput");
			addPair(Controller::LEFT_TRACK_INPUT, "LeftTread");
			addPair(Controller::RIGHT_TRACK_INPUT, "RightTread");
			addPair(Controller::RIGHT_LEFT_INPUT, "Steer");
			addPair(Controller::BACK_FORWARD_INPUT, "Throtle");
			addPair(Controller::UP_DOWN_INPUT, "UpDown");
			addPair(Controller::BUTTON_1_INPUT, "Action1");
			addPair(Controller::BUTTON_2_INPUT, "Action2");
			addPair(Controller::BUTTON_3_INPUT, "Action3");
			addPair(Controller::BUTTON_4_INPUT, "Action4");
			addPair(Controller::BUTTON_3_4_INPUT, "Action5");
			addPair(Controller::CONSTANT_INPUT, "Constant");
			addPair(Controller::SIN_INPUT, "Sin");
		}

		// Registers the names of the controller type enum values.
		template<>
		EnumDesc<Controller::ControllerType>::EnumDesc()
		    : EnumDescriptor("ControllerType", typeid(Controller::ControllerType))
		{
			addPair(Controller::PLAYER_CONTROLLER, "Player");
			addPair(Controller::PRIMARY_CONTROLLER, "KeyboardRight");
			addPair(Controller::SECONDARY_CONTROLLER, "KeyboardLeft");
			addPair(Controller::PAD_ONE_CONTROLLER, "Joypad1");
			addPair(Controller::PAD_TWO_CONTROLLER, "Joypad2");
			addPair(Controller::AI_CHASE_CONTROLLER, "Chase");
			addPair(Controller::AI_FLEE_CONTROLLER, "Flee");
			addPair(Controller::NO_CONTROLLER, "None");
		}
	}
}

// INFERRED: RBX::Body::getDepth (placeholder name for 005e7370)

// Returns how many levels down the body is in its parent chain.
int RBX::Body::getDepth() const
{
	if (const Body* p = getParent())
		return p->getDepth() + 1;
	return 1;
}

namespace RBX
{
	__forceinline G3D::Vector3 getClippedSortedSize(const G3D::Vector3& v)
	{
		return v.max(G3D::Vector3(1.0f, 1.0f, 1.0f));
	}

	// Returns the joint spring stiffness for a part of the given size and shape.
	const float Constants::getJointK(const G3D::Vector3& gridSize, bool ball)
	{
		G3D::Vector3 sortedSize = Math::sortVector3(gridSize);
		G3D::Vector3 clippedSize = getClippedSortedSize(sortedSize);

		float JointKMultiplier = getJointKMultiplier(clippedSize, ball);

		if (sortedSize.x < 1.0)
			JointKMultiplier *= sortedSize.x;

		return JointKMultiplier * 960000.0f;
	}

	// Maps elasticity to a stepped multiplier.
	const float Constants::getElasticMultiplier(float elasticity)
	{
		if (elasticity < 0.05f)
			return 0.28f;
		else if (elasticity < 0.26f)
			return 0.42f;
		else if (elasticity < 0.51f)
			return 0.57f;
		else if (elasticity < 0.76f)
			return 0.8f;
		else
			return 1.0f;
	}

	// Looks up the stiffness multiplier for a clipped part size, for balls or blocks.
	const float Constants::getJointKMultiplier(const G3D::Vector3& clippedSortedSize, bool ball)
	{
		G3D::Vector3int16 size(clippedSortedSize);

		if (ball)
		{
			switch (size.x)
			{
				case 1:
					return 0.23f;
				case 2:
					return 1.49f;
				case 3:
					return 4.43f;
				case 4:
					return 11.5f;
				default:
					return (float)(size.x * size.x * size.x) * 0.175f;
			}
		}

		int x = size.x;

		switch (x)
		{
			case 1:
				switch (size.y)
				{
					case 1:
						switch (size.z)
						{
							case 1:
								return 0.91f;
							case 2:
								return 1.61f;
							case 3:
								return 2.0f;
							case 4:
								return 2.13f;
							default:
								return (float)size.z * 0.4f;
						}
					case 2:
					{
						int z = size.z;

						switch (z)
						{
							case 2:
								return 3.5f;
							case 3:
								return 4.16f;
							case 4:
								return 4.79f;
						}

						return (float)z < 15.0f ? (float)z * 0.9f : (float)z * 0.75f;
					}
					case 3:
						return (float)size.z < 7.0f ? (float)size.z * 1.66f : (float)size.z * 1.18f;
					case 4:
						return (float)size.z < 7.0f ? (float)size.z * 2.26f : (float)size.z * 1.53f;
					default:
						return ((float)size.y * 0.3f + 0.66f) * (float)size.z;
				}
			case 2:
				break;
			default:
				return (float)(size.z * size.y * x) * 0.25f;
		}

		int y = size.y;
		float value;

		switch (y)
		{
			case 2:
			{
				int z = size.z;

				switch (z)
				{
					case 2:
						return 7.34f;
					case 3:
						return 9.9f;
					case 4:
						return 11.22f;
				}

				value = (float)z;
				if (value < 15.0f)
					return value * 1.9f;
				break;
			}
			case 3:
			{
				int z = size.z;

				switch (z)
				{
					case 3:
						return 15.0f;
					case 4:
						return 19.0f;
				}

				value = (float)z;
				if (value < 15.0f)
					return value + value;
				break;
			}
			default:
				return ((float)y * 0.66f) * size.z;
		}

		return value * 1.5f;
	}

	const float Constants::getKmsMaxJointForce(float grid1, float grid2)
	{
		int grid1int = std::max(1, G3D::iRound(grid1));
		int grid2int = std::max(1, G3D::iRound(grid2));

		int width = std::max(grid1int, grid2int);
		int overlap = std::min(grid1int, grid2int);

		float force;

		if (width < 7)
		{
			force = MAX_LEGO_JOINT_FORCES_MEASURED[width];
		}
		else
		{
			force = MAX_LEGO_JOINT_FORCES_MEASURED[6] * (width / 7.0f);
		}

		force *= 0.5f;

		return force * overlap * 7500.0f;
	}

	// defined after its reader, so the initializer is not visible to it.
	const float Constants::MAX_LEGO_JOINT_FORCES_MEASURED[7] = {0.0f, 1.098f, 2.134f, 2.427f, 3.191f, 4.571f, 4.681f};

	// RBX::Constants::uiDt 006492f0: the 30 Hz UI step. INFERRED: written 1/30 (the exe holds the folded float).

	const float Constants::uiDt()
	{
		return 1.0f / 30.0f;
	}

	const float Constants::kernelDt()
	{
		return 1.0f / 4560.0f;
	}

	const int Constants::uiStepsPerSec()
	{
		return 30;
	}

	const int Constants::kernelStepsPerWorldStep()
	{
		return 19;
	}

	const float Constants::worldDt()
	{
		return 1.0f / 240.0f;
	}

	const int Constants::worldStepsPerUiStep()
	{
		return 8;
	}

	const int Constants::worldStepsPerSec()
	{
		return 240;
	}

	// Applies spring force between two points and breaks past the force limit.
	void PointToPointBreakConnector::computeForce(const float dt, bool throttling)
	{
		if (!broken)
		{
			const G3D::Vector3& force = (point1->getWorldPos() - point0->getWorldPos()) * -k;
			broken = Math::taxiCabMagnitude(force) > breakForce;
			point0->accumulateForce(-force);
			point1->accumulateForce(force);
		}
	}

	bool ContactConnector::isGeoPairWithinTolerance()
	{
		return geoPair.isWithinPointPlaneTolerance();
	}

	// Computes the hinge axis, current angle and angular speed between the two bodies.
	void RotateConnector::computeParams(G3D::Vector3& normal, float& rotation, float& rotVel)
	{
		G3D::Vector3 ray0base0_delta = ray0->getWorldPos() - base0->getWorldPos();
		normal = ray0base0_delta;
		normal.unitize();
		G3D::Vector3 ref0base0_delta = ref0->getWorldPos() - base0->getWorldPos();
		G3D::Vector3 ref1base0_delta = ref1->getWorldPos() - base0->getWorldPos();

		float funnyCalculation1 = normal.dot(ref0base0_delta);
		float funnyCalculation2 = normal.dot(ref1base0_delta);

		G3D::Vector3 ref0base0_delta_funny = ref0base0_delta - (normal * funnyCalculation1);
		G3D::Vector3 ref1base0_delta_funny = ref1base0_delta - (normal * funnyCalculation2);

		int oldWindings = windings;

		float tripleProdThing = ref0base0_delta_funny.cross(ref1base0_delta_funny).dot(normal);
		float dotThing = ref1base0_delta_funny.dot(ref0base0_delta_funny);

		float result = atan2(tripleProdThing, dotThing);

		if (lastRotation > G3D::halfPi())
		{
			if (result < -G3D::halfPi())
				windings = oldWindings + 1;
		}
		else if (lastRotation < -G3D::halfPi())
		{
			if (result > G3D::halfPi())
				windings = oldWindings - 1;
		}

		rotation = windings * Math::twoPi() + result;
		rotVel = rotation - (Math::twoPi() * oldWindings + lastRotation);
		lastRotation = result;
	}

	// Applies motor torque toward the goal angle.
	void RotateConnector::computeForce(const float dt, bool throttling)
	{
		G3D::Vector3 normal;
		float rotation;
		float rotVel;
		computeParams(normal, rotation, rotVel);

		float currentGoal = kernelInput.setGoal(rotation);

		float torqueMagnitude = (currentGoal - rotation) * k;
		G3D::Vector3 torque = normal * torqueMagnitude;

		ref0->getBody()->accumulateTorque(-torque);
		ref1->getBody()->accumulateTorque(torque);
	}

	int ContactConnector::numActiveConnectors;
	int ContactConnector::numInactiveConnectors;

	// Returns the share of contact connectors in use and resets the counters.
	float ContactConnector::percentConnectorsActive()
	{
		int sum = numActiveConnectors + numInactiveConnectors;
		float answer = (sum == 0) ? -1.0f : (float)numActiveConnectors / sum;
		numActiveConnectors = 0;
		numInactiveConnectors = 0;
		return answer;
	}

	// Computes contact spring and friction forces when the two shapes overlap.
	void ContactConnector::computeForce(const float dt, bool throttling)
	{
		PairParams params;
		geoPair.computeLengthNormalPosition(params);

		if (params.length < 0.0f)
		{
			numActiveConnectors++;
			float normalVel;
			G3D::Vector3 perpVel;
			geoPair.computeNormalPerpVel(normalVel, perpVel, params);
			frictionOffset += dt * perpVel;

			float frictionSpring = k * 0.2f;
			float mag = frictionOffset.magnitude() * frictionSpring;
			float maxFriction = kFriction * forceMagLast;

			if (maxFriction < mag && mag > 0.00000001)
				frictionOffset *= (maxFriction / mag);

			frictionOffset -= params.normal * frictionOffset.dot(params.normal);

			float newThreshold;
			if (threshold != 0)
			{
				newThreshold = (threshold + 0.01f) * 0.999f - 0.01f;
			}
			else
			{
				if (firstApproach == 0)
					newThreshold = 0;
				else
					newThreshold = params.length;
			}
			threshold = newThreshold;

			float newFirstApproach;
			if (firstApproach != 0)
				newFirstApproach = (firstApproach + 0.01f) * 0.999f - 0.01f;
			else
				newFirstApproach = params.length;
			firstApproach = newFirstApproach;

			float kApplied = normalVel < 0 ? k : kNeg;
			float springForce = (firstApproach - params.length) * kApplied;
			forceMagLast = springForce;
			forceMagLast = params.length <= threshold ? forceMagLast : 0.0f;

			G3D::Vector3 frictionForce = frictionOffset * frictionSpring;
			G3D::Vector3 force = (forceMagLast * params.normal) - frictionForce;
			geoPair.forceToBodies(force, params.position);
		}
		else
		{
			numInactiveConnectors++;
			firstApproach = 0;
			threshold = 0;
			forceMagLast = 0;
		}
	}

	bool ContactConnector::canThrottle() const
	{
		return geoPair.getBody(0)->getCanThrottle() && geoPair.getBody(1)->getCanThrottle();
	}

	// Sets contact stiffness and friction values and clears history.
	ContactConnector::ContactConnector(float _k, float _kNeg, float _kFriction) : geoPair()
	{
		k = _k;
		kNeg = _kNeg;
		kFriction = _kFriction;
		frictionOffset = G3D::Vector3::zero();
		firstApproach = 0;
		threshold = 0;
		forceMagLast = 0;
	}

	// Applies spring force and breaks when pulled apart along the face normal too hard.
	void NormalBreakConnector::computeForce(const float dt, bool throttling)
	{
		if (!broken)
		{
			const G3D::Vector3& worldNormal = Math::getWorldNormal(normalIdBody0, point0->getBody()->getPV().position);
			const G3D::Vector3& force = -k * (point1->getWorldPos() - point0->getWorldPos());
			float forceDot = force.dot(worldNormal);
			broken = -forceDot > breakForce;
			forceToPoints(force);
		}
	}

	Body* PointToPointBreakConnector::getBody(int i)
	{
		return i == 0 ? point0->getBody() : point1->getBody();
	}

	RotateConnector::RotateConnector(Point* base0, Point* ray0, Point* ref0, Point* ref1, float kValue, float armLength)
	    : k(kValue * armLength * armLength),
	      base0(base0),
	      ray0(ray0),
	      ref0(ref0),
	      ref1(ref1),
	      lastRotation(0.0f),
	      windings(0)
	{
	}

	Body* RotateConnector::getBody(int i)
	{
		return i == 0 ? ref0->getBody() : ref1->getBody();
	}

	// Spring energy 0.5 * k * |p1 - p0|^2.
	float PointToPointBreakConnector::potentialEnergy()
	{
		float distance = (point1->getWorldPos() - point0->getWorldPos()).length();
		return k * distance * distance * 0.5f;
	}

	// True if a point-plane pair is still within 0.02 of touching.
	bool GeoPair::isWithinPointPlaneTolerance()
	{
		if (geoPairType == POINT_PLANE_PAIR)
		{
			PairParams params;
			computePointPlane(params);
			return params.length < 0.02f;
		}
		return true;
	}

	Joint::Joint(Primitive* prim0, Primitive* prim1, const G3D::CoordinateFrame& _jointCoord0,
	    const G3D::CoordinateFrame& _jointCoord1)
	    : Edge(prim0, prim1),
	      jointOwner(NULL),
	      active(false)
	{
		jointCoord0 = Math::snapToGrid(_jointCoord0, 0.1f);
		jointCoord1 = Math::snapToGrid(_jointCoord1, 0.1f);
	}

	Joint::Joint() : Edge(NULL, NULL), jointOwner(NULL), active(false), jointCoord0(), jointCoord1() {}

	Joint::~Joint() {}

	// Changes a connected primitive, telling the world before and after.
	void Joint::setPrimitive(int i, Primitive* p)
	{
		if (p != getPrimitive(i))
		{
			World* world = getWorld();
			if (world && getPrimitive(i))
				world->onJointPrimitiveNulling(this, getPrimitive(i));
			Edge::setPrimitive(i, p);
			if (world && p)
				world->onJointPrimitiveSet(this, p);
		}
	}

	// Changes one joint frame and tells the world.
	void Joint::setJointCoord(int i, const G3D::CoordinateFrame& c)
	{
		if (c != getJointCoord(i))
		{
			if (i == 0)
				jointCoord0 = c;
			else
				jointCoord1 = c;

			World* world = getWorld();
			if (world)
			{
				world->removeJoint(this);
				world->insertJoint(this);
			}
		}
	}

	bool Joint::canBuildJointLoose(Primitive* p0, Primitive* p1, NormalId nId0, NormalId nId1)
	{
		return canBuildJoint(p0, p1, nId0, nId1, 0.05f, 0.05f);
	}

	bool Joint::canBuildJointTight(Primitive* p0, Primitive* p1, NormalId nId0, NormalId nId1)
	{
		return canBuildJoint(p0, p1, nId0, nId1, 0.01f, 0.01f);
	}

	IJointOwner* Joint::getJointOwner() const
	{
		return jointOwner;
	}

	bool Joint::canBuildJoint(
	    Primitive* p0, Primitive* p1, NormalId nId0, NormalId nId1, float angleMax, float planarMax)
	{
		if (!Math::fuzzyAxisAligned(p0->getCoordinateFrame().rotation, p1->getCoordinateFrame().rotation, angleMax))
			return false;

		Face f0 = p0->getFaceInWorld(nId0);
		Face f1 = p1->getFaceInWorld(nId1);
		if (!Face::hasOverlap(f0, f1, 0.35f))
			return false;

		if (!Face::overlapWithinPlanes(f0, f1, planarMax))
			return false;

		return true;
	}

	void Joint::setJointOwner(IJointOwner* value)
	{
		jointOwner = value;
	}

	// Reports whether both attachment frames coincide in the world.
	bool RigidJoint::isAligned()
	{
		G3D::CoordinateFrame c0 = getPrimitive(0)->getCoordinateFrame() * jointCoord0;
		G3D::CoordinateFrame c1 = getPrimitive(1)->getCoordinateFrame() * jointCoord1;
		return Math::fuzzyEq(c0, c1, 1e-5f, 1e-5f);
	}

	// Returns where the moving part must be to line up with the stationary one.
	G3D::CoordinateFrame RigidJoint::align(Primitive* pMove, Primitive* pStay)
	{
		const G3D::CoordinateFrame& cMove = getJointCoord(pMove == getPrimitive(0) ? 0 : 1);
		const G3D::CoordinateFrame& cStay = getJointCoord(pStay == getPrimitive(0) ? 0 : 1);
		G3D::CoordinateFrame jointWorld = pStay->getCoordinateFrame() * cStay;
		return jointWorld * cMove.inverse();
	}

	// Builds both attachment frames from the first part's face.
	void RigidJoint::faceIdToCoords(
	    Primitive* p0, Primitive* p1, NormalId nId0, NormalId nId1, G3D::CoordinateFrame& c0, G3D::CoordinateFrame& c1)
	{
		c0 = p0->getFaceCoordInObject(nId0);
		G3D::CoordinateFrame jointInWorld = p0->getCoordinateFrame() * c0;
		c1 = p1->getCoordinateFrame().toObjectSpace(jointInWorld);
	}

	// Returns the child's frame relative to the parent through the joint.
	G3D::CoordinateFrame RigidJoint::getChildInParent(Primitive* parent, Primitive* child)
	{
		const G3D::CoordinateFrame& c0 = getJointCoord(parent == getPrimitive(0) ? 0 : 1);
		const G3D::CoordinateFrame& c1 = getJointCoord(child == getPrimitive(0) ? 0 : 1);

		return c0 * c1.inverse();
	}

	// True if attached to a simulation job.
	bool MechanismTracker::tracking()
	{
		if (this->simJob)
			return true;
		return false;
	}

	// Returns the simulation job of a primitive's assembly, or null.
	SimJob* SimJob::getSimJobFromPrimitive(const Primitive* primitive)
	{
		Assembly* assembly;
		if (primitive && (assembly = primitive->getAssembly()))
			return assembly->getSimJob();
		return 0;
	}

	SimJob::SimJob() {}

	AssemblySimJob::AssemblySimJob(Assembly* assembly) : assembly(assembly) {}

	// Detaches from the current simulation job.
	void MechanismTracker::stopTracking()
	{
		if (simJob)
		{
			fastRemoveShort(simJob->mechanisms, this);
			simJob = NULL;
		}
	}

	SimJob* MechanismTracker::getSimJob()
	{
		return simJob;
	}

	// Moves the tracker to another simulation job.
	void MechanismTracker::setSimJob(SimJob* job)
	{
		stopTracking();
		if (job)
		{
			job->mechanisms.push_back(this);
			simJob = job;
		}
	}

	// Moves every tracker from one job to another.
	void SimJob::transferMechanisms(SimJob* from, SimJob* to)
	{
		while (!from->mechanisms.empty())
		{
			from->mechanisms.back()->setSimJob(to);
		}
	}

	// Walks up or down the stage chain to the requested stage type.
	IStage* IPipelined::getStage(IStage::StageType stageType) const
	{
		IStage* stage = currentStage;
		while (stage->getStageType() != stageType)
		{
			stage = static_cast<int>(stage->getStageType()) > static_cast<int>(stageType) ? stage->getUpstream()
			                                                                              : stage->getDownstream();
		}
		return stage;
	}

	void IPipelined::removeFromPipeline(IStage*)
	{
		currentStage = NULL;
	}

	void IPipelined::putInKernel(Kernel* kernel)
	{
		currentStage = kernel;
	}

	void IPipelined::putInPipeline(IStage* stage)
	{
		currentStage = stage;
	}

	void IPipelined::putInStage(IStage* stage)
	{
		currentStage = stage;
	}

	void IPipelined::removeFromStage(IStage*)
	{
		currentStage = currentStage->getUpstream();
	}

	Kernel* IPipelined::getKernel() const
	{
		return static_cast<Kernel*>(getStage(static_cast<IStage::StageType>(7)));
	}

	void IPipelined::removeFromKernel()
	{
		currentStage = currentStage->getUpstream();
	}
}
