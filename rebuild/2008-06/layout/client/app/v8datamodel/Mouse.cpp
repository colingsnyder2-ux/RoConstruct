// Mouse.cpp
// The scripting Mouse object: target, ray, hit position and mouse events.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Mouse.h"
#include "v8datamodel/MouseCommand.h"
#include "v8datamodel/Feature.h"

namespace RBX
{
	const char sMouse[] = "Mouse"; // 0084b260 (classDescriptor 005fe7f0)

	// Dynamic initializers 007f8c40..007f8f30 (in this order).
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
}
