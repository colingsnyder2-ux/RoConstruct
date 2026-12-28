// Instance.cpp
// The Instance tree node: children, names, events, XML saving and loading, and cloning.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define ROC_CHILDADDED_IMPLICIT_COPY // raise() 005584c0 inlines the implicit copy of ChildAdded
#include "v8tree/PropertyChanged.h"
#include "v8datamodel/Workspace.h"
#include "AppUnit558_2008/InstanceDescendantRemoving2008.h"
#include "v8xml/SerializerV2.h"
#include "util/GuidRegistry.h"
#include "SelectionGroup.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/JointsService.h"
#include "AuthoringSettings.h"

#include "util/Object.inl"
#include "reflection/signal.inl"
#include "AppLeaves2008/DHTMLWindowService2008.h"
#include "AppLeaves2008/DHTMLWindow2008.h"
#include "InstanceGuidRegistry.h"
#include "GlobalSettingsValues.h"
#include "v8tree/ChildRemovedEvent.h"
#include "v8tree/InstanceAncestry.h"

namespace RBX
{
	extern const char sInstance[] = "Instance";

	// Returns true if the given instance is this one or inside it.
	bool Instance::contains(const Instance* child) const
	{
		while (child)
		{
			if (child == this)
				return true;
			child = child->parent;
		}
		return false;
	}

	// Returns the first child with the given name.
	Instance* Instance::findFirstChildByName(const std::string& findName) const
	{
		if (!children)
			return NULL;
		const std::vector<boost::shared_ptr<Instance> >& c = *children;
		for (size_t i = 0; i < c.size(); i++)
		{
			if (c[i]->name == findName)
				return c[i].get();
		}
		return NULL;
	}

	void Instance::promoteChildren()
	{
		while (numChildren())
			getChild(0)->setParent(getParent());
	}

	void Instance::removeAllChildren()
	{
		while (children)
			children->back()->setParent(NULL);
	}

	class RaiseDescendentAdded2
	{
		const Instance* notifier;
		Listener<Instance, DescendantAdded>* listener;

	public:
		RaiseDescendentAdded2(const Instance* notifier, Listener<Instance, DescendantAdded>* listener)
		    : notifier(notifier), listener(listener)
		{
		}

		// Raises DescendantAdded for an instance and all its descendants.
		void operator()(Instance* instance)
		{
			const Instance* receiver = notifier;
			Instance* parent = instance->parent;
			receiver->Notifier<Instance, DescendantAdded>::raise(DescendantAdded(instance, parent), listener);
			instance->for_eachChild(*this);
		}
	};

	template <>
	inline Reflection::MemberDescriptorContainer<Reflection::PropertyDescriptor>::ConstIterator&
	Reflection::MemberDescriptorContainer<Reflection::PropertyDescriptor>::ConstIterator::operator++()
	{
		++iter;
		return *this;
	}

	// Writes all properties as XML children.
	void Instance::writeProperties(XmlElement* container) const
	{
		Reflection::ConstPropertyIterator iter = properties_begin();
		while (iter != properties_end())
		{
			const Reflection::PropertyDescriptor& descriptor = iter.getDescriptor();
			XmlElement* child = descriptor.write(this, false);
			if (child)
				container->addChild(child);
			++iter;
		}
	}

	// Detaches the instance and removes its whole subtree.
	void Instance::remove()
	{
		boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > c = children.read();
		setParent(NULL);
		if (c)
			std::for_each(c->begin(), c->end(), boost::bind(&Instance::remove, _1));
	}

	boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > Instance::getChildren2()
	{
		return children.read();
	}

	// Detaches and releases all children before destruction.
	void Instance::predelete()
	{
		while (children)
		{
			boost::shared_ptr<Instance> child;
			{
				boost::shared_ptr<std::vector<boost::shared_ptr<Instance> > > c = children.write();
				child = c->back();

				signalDescendentRemoving(child, this, NULL);
				onChildRemoving(child.get());
				child->parent = NULL;

				c->pop_back();
				if (c->size() == 0)
					children.reset();
			}

			event_childRemoved.fire(this, child);
			Notifier<Instance, ChildRemoved>::raise(ChildRemoved(child.get()));

			child->onAncestorChanged(AncestorChanged(child.get(), this, NULL));
			child->raisePropertyChanged(propParent);
		}
	}

	Reflection::SignalDesc<Instance, void(boost::shared_ptr<Instance>)> Instance::event_childAdded(
	    "ChildAdded", "child");
	Reflection::SignalDesc<Instance, void(boost::shared_ptr<Instance>)> Instance::event_childRemoved(
	    "ChildRemoved", "child");
	Reflection::SignalDesc<Instance, void(boost::shared_ptr<Instance>)> Instance::event_descendentAdded(
	    "DescendantAdded", "descendant");
	Reflection::SignalDesc<Instance, void(boost::shared_ptr<Instance>)> Instance::event_descendentRemoving(
	    "DescendantRemoving", "descendant");
	Reflection::SignalDesc<Instance, void(boost::shared_ptr<Instance>)> Instance::event_ancestryChanged(
	    "AncestryChanged", "child");
	Reflection::SignalDesc<Instance, void(const Reflection::PropertyDescriptor*)> Instance::event_propertyChanged(
	    "Changed", "property");
}

RBX::Reflection::SignalDesc<RBX::Instance,
    void(boost::shared_ptr<RBX::Instance>, const RBX::Reflection::PropertyDescriptor*)>
    RBX::Instance::event_itemChanged("ItemChanged", "object", "descriptor");

namespace RBX
{
	// Anchors or unanchors all parts below this instance.
	void Instance::applyAnchoredToChildren(AnchorAction value)
	{
		if (children)
		{
			boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > list = children.read();
			std::vector<boost::shared_ptr<Instance> >::const_iterator end = list->end();
			std::vector<boost::shared_ptr<Instance> >::const_iterator it = list->begin();
			for (; it != end; ++it)
			{
				Instance* child = it->get();
				if (PartInstance* part = dynamic_cast<PartInstance*>(child))
					part->setAnchored(value.value);
				else
					child->applyAnchoredToChildren(value);
			}
		}
	}

	Reflection::BoundProp<bool, 1> Instance::propArchivable(
	    "archivable", "Behavior", &Instance::archivable, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundFuncDesc<Instance, boost::shared_ptr<Instance>(std::string, bool), 2> func_findFirstChild(
	    &Instance::findFirstChildByName2, "FindFirstChild", "name", "recursive", false,
	    Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<Instance, boost::shared_ptr<Instance>(), 0> func_clone(
	    &Instance::clone, "Clone", Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<Instance, void(), 0> func_remove(
	    &Instance::remove, "Remove", Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<Instance, boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >(), 0>
	    func_childrenOld(&Instance::getChildren2, "children", Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<Instance, boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >(), 0>
	    func_children(&Instance::getChildren2, "GetChildren", Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<Instance, bool(boost::shared_ptr<Instance>), 1> func_isDescendantOf(
	    &Instance::isDescendentOf2, "IsDescendantOf", "ancestor",
	    Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<Instance, bool(boost::shared_ptr<Instance>), 1> func_isAncestorOf(
	    &Instance::isAncestorOf2, "IsAncestorOf", "descendant",
	    Reflection::FunctionDescriptor::NeedTrustedCaller);
}

// Returns the first child with the given class name.
RBX::Instance* RBX::Instance::findFirstChildByClassName(std::string className) const
{
	if (children)
	{
		std::vector<boost::shared_ptr<Instance> >::const_iterator end = children->end();
		for (std::vector<boost::shared_ptr<Instance> >::const_iterator it = children->begin(); it != end; ++it)
			if ((*it)->getClassNameStr() == className)
				return it->get();
	}
	return NULL;
}

namespace RBX
{
	// Returns the dotted path of names from below the root.
	std::string Instance::getFullName() const
	{
		if (parent)
		{
			if (parent->parent)
				return parent->getFullName() + "." + name;
			return name;
		}
		return "";
	}

	Instance::Instance() : parent(0), name("Instance"), archivable(true)
	{
		InterlockedIncrement(&instanceCount);
	}

	Instance::Instance(const char* value) : parent(0), name(value), archivable(true)
	{
		InterlockedIncrement(&instanceCount);
	}

	Instance::~Instance()
	{
		InterlockedDecrement(&instanceCount);
	}
}

boost::shared_ptr<RBX::Instance> RBX::Instance::createChild(const Name& className)
{
	return AbstractFactoryProduct::create(className);
}

namespace RBX
{
	const Reflection::PropDescriptor<Instance, std::string> Instance::desc_Name(
	    "Name", "Data", &Instance::getName, &Instance::setName, Reflection::PropertyDescriptor::STANDARD);

	const Reflection::RefPropDescriptor<Instance, Instance> Instance::propParent(
	    "Parent", "Data", &Instance::getParent, &Instance::setParent, Reflection::PropertyDescriptor::UI);

	GuidRegistry* guidRegistry = 0;
	boost::once_flag guidRegistryInitialized = BOOST_ONCE_INIT;

	void initializeGuidRegistry()
	{
		guidRegistry = new GuidRegistry;
	}

	// Reparents the instance, rejecting cycles and raising the tree events.
	void Instance::setParent(Instance* newParent)
	{
		Instance* previousParent = parent;
		if (newParent == previousParent)
			return;
		if (this == newParent)
		{
			std::string message = G3D::format("Attempt to set %s as its own parent", getFullName().c_str());
			throw std::runtime_error(message);
		}
		if (isAncestorOf(newParent))
		{
			std::string message = G3D::format("Attempt to set parent of %s to %s results in circular reference",
			    getFullName().c_str(), newParent->getFullName().c_str());
			throw std::runtime_error(message);
		}
		boost::shared_ptr<Instance> oldParent = shared_from(previousParent);
		boost::shared_ptr<Instance> self = shared_from_this();
		if (oldParent)
		{
			if (!oldParent->contains(newParent))
				signalDescendentRemoving(self, oldParent.get(), newParent);
			oldParent->onChildRemoving(this);
			boost::shared_ptr<std::vector<boost::shared_ptr<Instance> > >& c = oldParent->children.write();
			c->erase(std::find(c->begin(), c->end(), self));
			if (c->size() == 0)
				oldParent->children.reset();
			parent = 0;
			event_childRemoved.fire(oldParent.get(), self);
			oldParent->Notifier<Instance, ChildRemoved>::raise(ChildRemoved(this));
			oldParent->onChildRemoved(this);
			if (oldParent->numChildren() == 0)
				oldParent->onLastChildRemoved();
		}
		if (newParent)
			newParent->children.write()->push_back(self);
		parent = newParent;
		if (newParent)
		{
			newParent->onChildAdded(this);
			if (!newParent->contains(oldParent.get()))
				signalDescendentAdded(this, newParent, oldParent.get());
			newParent->Notifier<Instance, ChildAdded>::raise(ChildAdded(this));
			event_childAdded.fire(newParent, self);
		}
		onAncestorChanged(AncestorChanged(this, oldParent.get(), newParent));
		raisePropertyChanged(propParent);
	}

	// Propagates an ancestry change to children and listeners.
	void Instance::onAncestorChanged(const AncestorChanged& event)
	{
		typedef std::vector<boost::shared_ptr<Instance> >::const_iterator Iterator;
		if (children)
		{
			boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > copy = children.read();
			for (Iterator it = copy->begin(); it != copy->end(); ++it)
				(*it)->onAncestorChanged(event);
		}
		event_ancestryChanged.fire(this, shared_from(event.child));
		Notifier<Instance, AncestorChanged>::raise(event);
	}
}

// Renames the instance and notifies on change.
void RBX::Instance::setName(const std::string& value)
{
	if (name != value)
	{
		name = value;
		raisePropertyChanged(desc_Name);
	}
}

bool RBX::Instance::askAddChild(const Instance*) const
{
	return false;
}

bool RBX::Instance::askSetParent(const Instance*) const
{
	return false;
}

void RBX::Instance::onChildAdded(Instance*) {}

void RBX::Instance::onChildRemoving(Instance*) {}

void RBX::Instance::onChildRemoved(Instance*) {}

void RBX::Instance::onLastChildRemoved() {}

void RBX::Instance::onServiceProvider(const ServiceProvider*, const ServiceProvider*) {}

// Bubbles a child's property change up to the parent.
void RBX::Instance::onChildChanged(Instance* instance, const PropertyChanged& event)
{
	Instance* p = parent;
	if (p)
		p->onChildChanged(instance, event);
}

namespace RBX
{
	void Instance::onAddListener(Listener<Instance, DescendantAdded>* listener) const
	{
		for_eachChild(RaiseDescendentAdded2(this, listener));
	}

	// Tells a new ChildAdded listener about existing children.
	void Instance::onAddListener(Listener<Instance, ChildAdded>* listener) const
	{
		if (children)
		{
			boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > values = children.read();
			std::vector<boost::shared_ptr<Instance> >::const_iterator end = values->end();
			std::vector<boost::shared_ptr<Instance> >::const_iterator it = values->begin();
			for (; it != end; ++it)
				Notifier<Instance, ChildAdded>::raise(ChildAdded(it->get()), listener);
		}
	}

#if !defined(NATIVE_DESCENDANT_HELPERS_ONLY) && !defined(NATIVE_DESCENDANT_REMOVE_ONLY)
	// Fires the descendant added events.
	void Instance::onDescendentAdded(Instance* instance)
	{
		if (Notifier<Instance, DescendantAdded>::hasListeners())
			Notifier<Instance, DescendantAdded>::raise(DescendantAdded(instance, instance->getParent()));
		event_descendentAdded.fire(this, shared_from(instance));
	}
#endif

#if !defined(NATIVE_DESCENDANT_HELPERS_ONLY) && !defined(NATIVE_DESCENDANT_ADD_ONLY)
	// Fires the descendant removing events.
	void Instance::onDescendentRemoving(const boost::shared_ptr<Instance>& instance)
	{
		event_descendentRemoving.fire(this, instance);
		if (Notifier<Instance, DescendantRemoving>::hasListeners())
			Notifier<Instance, DescendantRemoving>::raise(DescendantRemoving(instance, shared_from(instance->parent)));
	}
#endif

	// Returns the index of a child in the child list.
	int Instance::findChildIndex(const Instance* child) const
	{
		const std::vector<boost::shared_ptr<Instance> >& all = *children;
		std::vector<boost::shared_ptr<Instance> >::const_iterator it =
		    std::find(all.begin(), all.end(), const_cast<Instance*>(child)->shared_from_this());
		return it - all.begin();
	}

	// Loads every Item element as a child.
	void Instance::readChildren(const XmlElement* element, IReferenceBinder& binder)
	{
		if (element)
		{
			for (const XmlElement* child = element->findFirstChildByTag(tag_Item); child;
			    child = element->findNextChildWithSameTag(child))
			{
				readChild(child, binder);
			}
		}
	}
}

// Loads one property from its XML element.
void RBX::Instance::readProperty(const XmlElement* element, IReferenceBinder& binder)
{
	const Name* name = NULL;
	if (const XmlAttribute* attribute = element->findAttribute(name_name))
	{
		if (attribute->getValue(name))
		{
			Reflection::PropertyIterator property = findProperty(*name);
			if (property != properties_end())
				(*property).read(element, binder);
		}
	}
}

namespace RBX
{
	void SelectionGroup::add(Instance* instance)
	{
		const Reflection::ClassDescriptor* key = &instance->getDescriptor();
		(*this)[key].push_back(shared_from(instance));
	}

	std::string Instance::getClassNameStr() const
	{
		return getClassName().toString();
	}

	static Reflection::PropDescriptor<Instance, std::string> prop_className(
	    "className", "Data", &Instance::getClassNameStr, NULL, Reflection::PropertyDescriptor::UI);
}

template class std::_Tree<std::_Tmap_traits<boost::signals::detail::stored_group,
    std::list<boost::signals::detail::connection_slot_pair,
        std::allocator<boost::signals::detail::connection_slot_pair> >,
    boost::function2<bool, boost::signals::detail::stored_group, boost::signals::detail::stored_group,
        std::allocator<boost::function_base> >,
    std::allocator<std::pair<boost::signals::detail::stored_group const,
        std::list<boost::signals::detail::connection_slot_pair,
            std::allocator<boost::signals::detail::connection_slot_pair> > > >,
    0> >;
template class std::list<boost::signals::detail::connection_slot_pair,
    std::allocator<boost::signals::detail::connection_slot_pair> >;

namespace RBX
{
	// Deserializes the first instance from an XML tree.
	inline boost::shared_ptr<Instance> fromXmlRoot(XmlElement* root)
	{
		SerializerV2::isolateHandles(root);
		std::vector<boost::shared_ptr<Instance> > instances;
		SerializerV2 serializer;
		serializer.loadInstances(root, instances);
		if (instances.empty())
			return boost::shared_ptr<Instance>();
		return instances.front();
	}

	// Copies the instance by writing it to XML and reading it back.
	boost::shared_ptr<Instance> Instance::clone()
	{
		XmlElement* top = SerializerV2::newRootElement();
		top->addChild(write());
		boost::scoped_ptr<XmlElement> root(top);
		return fromXmlRoot(root.get());
	}

	// Serializes an archivable instance and its children to XML.
	XmlElement* Instance::write()
	{
		if (archivable && getClassName() != Name::getNullName())
		{
			XmlElement* element = new XmlElement(tag_Item);
			element->addAttribute(tag_class, &getClassName());
			element->addAttribute(name_referent, InstanceHandle(this));
			writeProperties(element->addChild(tag_Properties));
			writeChildren(element);
			return element;
		}
		return new XmlElement(tag_External, InstanceHandle(this));
	}

	// Appends each child's XML to the container.
	void Instance::writeChildren(XmlElement* container)
	{
		if (children)
		{
			const std::vector<boost::shared_ptr<Instance> >& list = *children;
			for (std::vector<boost::shared_ptr<Instance> >::const_iterator it = list.begin(); it != list.end(); ++it)
			{
				XmlElement* element = (*it)->write();
				if (element)
					container->pushBackChild(element);
			}
		}
	}

	// Fires property changed notifications here and on the parent chain.
	void Instance::raisePropertyChanged(const Reflection::PropertyDescriptor& descriptor)
	{
		PropertyChanged event(Reflection::Property(descriptor, this));
		Notifier<Instance, PropertyChanged>::raise(event);
		if (!event_propertyChanged.empty(this))
			event_propertyChanged.fire(this, &descriptor);
		Instance* p = parent;
		if (p)
			p->onChildChanged(this, event);
	}

	inline CanAggregateChanged::CanAggregateChanged(const CanAggregateChanged& other) : canClump(other.canClump) {}
}

#pragma auto_inline(off)
namespace RBX
{
	// Notifies each new ancestor that a descendant was added.
	void Instance::signalDescendentAdded(Instance* instance, Instance* beginParent, Instance* oldParent)
	{
		for (Instance* p = beginParent; p != NULL; p = p->parent)
		{
			if (p == oldParent)
				break;
			if (p->isAncestorOf(oldParent))
				break;
			p->onDescendentAdded(instance);
		}

		boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > c = instance->children.read();
		if (c)
		{
			for (std::vector<boost::shared_ptr<Instance> >::const_iterator iter = c->begin(); iter != c->end(); iter++)
				signalDescendentAdded((*iter).get(), beginParent, oldParent);
		}
	}

	// Notifies each old ancestor that a descendant is being removed.
	void Instance::signalDescendentRemoving(
	    const boost::shared_ptr<Instance>& instance, Instance* beginParent, Instance* newParent)
	{
		for (Instance* p = beginParent; p != NULL; p = p->parent)
		{
			if (p == newParent)
				break;
			if (p->isAncestorOf(newParent))
				break;
			p->onDescendentRemoving(instance);
		}

		boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > c = instance->children.read();
		if (c)
		{
			for (std::vector<boost::shared_ptr<Instance> >::const_iterator iter = c->begin(); iter != c->end(); iter++)
				signalDescendentRemoving(*iter, beginParent, newParent);
		}
	}
}

#pragma auto_inline(on)

namespace RBX
{
	void Instance::readProperties(const XmlElement* container, IReferenceBinder& binder)
	{
		for (const XmlElement* i = container->firstChild(); i != NULL; i = i->nextSibling())
			readProperty(i, binder);
	}

	// Creates a child of the class named in the XML element and reads it.
	void Instance::readChild(const XmlElement* childElement, IReferenceBinder& binder)
	{
		const Name* className = NULL;
		const XmlAttribute* classAttrib = childElement->findAttribute(tag_class);
		if (classAttrib)
		{
			if (classAttrib->getValue(className))
			{
				boost::shared_ptr<Instance> childInstance = createChild(*className);
				if (childInstance)
				{
					childInstance->read(childElement, binder);
					if (childInstance)
						childInstance->setParent(this);
				}
				else
				{
					const XmlAttribute* nameRef = childElement->findAttribute(name_referent);
					if (nameRef)
						binder.announceID(nameRef, NULL);
				}
			}
		}
	}

	// Loads an instance from XML, registering its id and reading properties and children.
	void Instance::read(const XmlElement* element, IReferenceBinder& binder)
	{
		const XmlAttribute* nameRef = element->findAttribute(name_referent);
		if (nameRef)
			binder.announceID(nameRef, this);
		if (element->getTag() == tag_Item)
		{
			const XmlElement* properties = element->findFirstChildByTag(tag_Properties);
			if (properties)
				readProperties(properties, binder);
			readChildren(element, binder);
		}
		else
			readProperty(element, binder);
	}

	void Instance::predelete(Instance* instance)
	{
		instance->predelete();
	}

	// Returns true if this instance is an ancestor of the given one.
	bool Instance::isAncestorOf2(boost::shared_ptr<Instance> descendent)
	{
		return isAncestorOf(descendent.get());
	}

	// Returns true if this instance is a descendant of the given one.
	bool Instance::isDescendentOf2(boost::shared_ptr<Instance> ancestor)
	{
		return isDescendentOf(ancestor.get());
	}

	boost::shared_ptr<Instance> Instance::findFirstChildByName2(std::string findName, bool recursive)
	{
		return recursive ? shared_from(findFirstChildByNameRecursive(findName))
		                 : shared_from(findFirstChildByName(findName));
	}

	// Searches the whole subtree for a child with the given name, checking direct children first.
	Instance* Instance::findFirstChildByNameRecursive(const std::string& findName) const
	{
		Instance* foundChild = findFirstChildByName(findName);
		if (foundChild)
			return foundChild;
		if (!children)
			return NULL;
		const std::vector<boost::shared_ptr<Instance> >& c = *children;
		for (size_t i = 0; i < c.size(); i++)
		{
			Instance* child = c[i]->findFirstChildByNameRecursive(findName);
			if (child)
				return child;
		}
		return NULL;
	}
}

// INFERRED: std::allocator<boost::function_base> (boost default).

typedef boost::_bi::bind_t<void,
    boost::_mfi::mf3<void, DHTMLWindow, boost::shared_ptr<RBX::Instance>, RBX::Reflection::PropertyDescriptor const&,
        std::string>,
    boost::_bi::list4<boost::_bi::value<boost::shared_ptr<DHTMLWindow> >,
        boost::_bi::value<boost::shared_ptr<RBX::Instance> >,
        boost::reference_wrapper<RBX::Reflection::PropertyDescriptor const>,
        boost::_bi::value<std::string> > >
    F;
