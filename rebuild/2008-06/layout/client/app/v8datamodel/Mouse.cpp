// Mouse.cpp
// Scripting Mouse object and ClickDetector.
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
}
