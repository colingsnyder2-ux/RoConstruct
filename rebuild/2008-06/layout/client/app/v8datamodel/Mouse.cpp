// Mouse.cpp
// The scripting Mouse object: target, ray, hit position and mouse events.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Mouse.h"
#include "v8datamodel/MouseCommand.h"
#include "v8datamodel/Feature.h"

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
}

#include "v8datamodel/ClickDetector.h"
#include "v8datamodel/PartInstance.h"
#include "Network/Players.h"
#include "v8datamodel/Workspace.h"

namespace RBX
{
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

#include "v8datamodel/Selection.h"
#include "v8datamodel/BrickColor.h"
#include "v8datamodel/ModelInstance.h"

namespace RBX
{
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
}
