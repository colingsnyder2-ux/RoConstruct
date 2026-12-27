// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8tree/PropertyChanged.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/Workspace.h"
#include "AppUnit558_2008/InstanceDescendantRemoving2008.h"
#include "v8xml/SerializerV2.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/DebugSettings.h"
#include "ErrorUploaderState.h"
#include "util/GuidRegistry.h"
#include "SelectionGroup.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/JointsService.h"
#include "AuthoringSettings.h"
#include "reflection/Metadata.h"
#include "humanoid/HumanoidStates3.h"

#include "util/Object.inl"
#include "v8tree/Service.inl"
#include "reflection/signal.inl"
#include "AppLeaves2008/DHTMLWindowService2008.h"

namespace RBX
{
	extern const char sInstance[] = "Instance";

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

	// 0055b360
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
		    : notifier(notifier),
		      listener(listener)
		{
		}

		void operator()(Instance* instance)
		{
			const Instance* receiver = notifier;
			Instance* parent = instance->parent;
			receiver->Notifier<Instance, DescendantAdded>::raise(DescendantAdded(instance, parent), listener);
			instance->for_eachChild(*this);
		}
	};

	template<>
	inline Reflection::MemberDescriptorContainer<Reflection::PropertyDescriptor>::ConstIterator& Reflection::
	    MemberDescriptorContainer<Reflection::PropertyDescriptor>::ConstIterator::operator++()
	{
		++iter;
		return *this;
	}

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
}

bool RBX::Instance::isDescendentOf(RBX::Instance const* node) const
{
	Instance* p = parent;
	while (node != p)
	{
		if (!p)
			return false;
		p = p->parent;
	}
	return true;
}

namespace RBX
{
	struct ChildRemoved
	{
		boost::shared_ptr<Instance> child;

		ChildRemoved(Instance* value) : child(shared_from(value)) {}
	};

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
}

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
	// dd: definition dropped, defined in FamA_TreeSignals.obj: void Instance::signalDescendentAdded(Instance* instance, Instance* beginParent, Instance* oldParent)
	// dd: definition dropped, defined in FamA_TreeSignals.obj: void Instance::signalDescendentRemoving(const boost::shared_ptr<Instance>& instance, Instance* begin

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

	extern long instanceCount;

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
}

ErrorUploader::data::data() {}

namespace RBX
{
	GuidRegistry* guidRegistry = 0;
	boost::once_flag guidRegistryInitialized = BOOST_ONCE_INIT;

	void initializeGuidRegistry()
	{
		guidRegistry = new GuidRegistry;
	}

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
	void Instance::onDescendentAdded(Instance* instance)
	{
		if (Notifier<Instance, DescendantAdded>::hasListeners())
			Notifier<Instance, DescendantAdded>::raise(DescendantAdded(instance, instance->getParent()));
		event_descendentAdded.fire(this, shared_from(instance));
	}
#endif

#if !defined(NATIVE_DESCENDANT_HELPERS_ONLY) && !defined(NATIVE_DESCENDANT_ADD_ONLY)
	void Instance::onDescendentRemoving(const boost::shared_ptr<Instance>& instance)
	{
		event_descendentRemoving.fire(this, instance);
		if (Notifier<Instance, DescendantRemoving>::hasListeners())
			Notifier<Instance, DescendantRemoving>::raise(DescendantRemoving(instance, shared_from(instance->parent)));
	}
#endif

	int Instance::findChildIndex(const Instance* child) const
	{
		const std::vector<boost::shared_ptr<Instance> >& all = *children;
		std::vector<boost::shared_ptr<Instance> >::const_iterator it =
		    std::find(all.begin(), all.end(), const_cast<Instance*>(child)->shared_from_this());
		return it - all.begin();
	}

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
	namespace Reflection
	{
		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::assignIDREF(
		    DescribedBase* instance, const InstanceHandle& handle) const
		{
			boost::shared_ptr<Instance> target = handle.getTarget();
			getset->setValue(instance, target.get());
		}

		template<typename Class, typename ReturnType>
		ReturnType* RefPropDescriptor<Class, ReturnType>::getValue(const DescribedBase* object) const
		{
			return getset->getValue(object);
		}

		template<typename Class, typename ReturnType>
		DescribedBase* RefPropDescriptor<Class, ReturnType>::getRefValue(const DescribedBase* object) const
		{
			return getValue(object);
		}
	}

	void SelectionGroup::add(Instance* instance)
	{
		const Reflection::ClassDescriptor* key = &instance->getDescriptor();
		(*this)[key].push_back(shared_from(instance));
	}

	void SelectionGroup::remove(Instance* instance)
	{
		const Reflection::ClassDescriptor* key = &instance->getDescriptor();
		iterator found = find(key);
		if (found != end())
		{
			std::vector<boost::shared_ptr<Instance> >::iterator current =
			    std::find(found->second.begin(), found->second.end(), shared_from(instance));
			if (current != found->second.end())
				found->second.erase(current);
		}
	}

	template Teams* ServiceProvider::create<Teams>() const;              // 004b3b40

// INFERRED: header path. Implicit instantiation through a non-inlined helper (explicit one crashes cl, C1001): shared_count 00456410, then weak_this at Script+0xe4. INFERRED: unconfirmed that it stays out of line.

	std::string Instance::getClassNameStr() const
	{
		return getClassName().toString();
	}

	// Verbatim from the authentic App/v8tree/Instance.cpp descriptor block (L22).
	static Reflection::PropDescriptor<Instance, std::string> prop_className(
	    "className", "Data", &Instance::getClassNameStr, NULL, Reflection::PropertyDescriptor::UI);
}

template class boost::shared_ptr<boost::signals::detail::signal_base_impl>;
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
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<AuthoringSettings, RBX::GlobalSettings::Item,
    sAuthoringSettings>::Creator::create() const;

namespace RBX
{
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

	boost::shared_ptr<Instance> Instance::clone()
	{
		XmlElement* top = SerializerV2::newRootElement();
		top->addChild(write());
		boost::scoped_ptr<XmlElement> root(top);
		return fromXmlRoot(root.get());
	}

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

	template<typename Class, typename DerivedClass, const char* ClassName>
	const typename FactoryProduct<Class, DerivedClass, ClassName>::Creator
	    FactoryProduct<Class, DerivedClass, ClassName>::creator;
}

// One explicit instantiation per class (getCreator() is public; creator is private): it instantiates that class's creator object, initializer and atexit destructor.
template const RBX::ICreator& RBX::FactoryProduct<DHTMLWindowService, RBX::Instance, sDHTMLWindowService>::getCreator();

namespace RBX
{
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
	bool Instance::isAncestorOf(const Instance* descendent) const
	{
		if (descendent)
		{
			do
			{
				descendent = descendent->parent;
				if (descendent == this)
					return true;
			} while (descendent);
		}
		return false;
	}

	void Instance::signalDescendentAdded(Instance* instance, Instance* beginParent, Instance* oldParent)
	{
		for (Instance* p = beginParent; p != NULL; p = p->parent)
		{
			if (p == oldParent)
				break;
			if (oldParent)
			{
				Instance* pp = oldParent->parent;
				if (pp == p || p->isAncestorOf(pp))
					break;
			}
			p->onDescendentAdded(instance);
		}

		boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > c = instance->children.read();
		if (c)
		{
			for (std::vector<boost::shared_ptr<Instance> >::const_iterator iter = c->begin(); iter != c->end(); iter++)
				signalDescendentAdded((*iter).get(), beginParent, oldParent);
		}
	}

	void Instance::signalDescendentRemoving(
	    const boost::shared_ptr<Instance>& instance, Instance* beginParent, Instance* newParent)
	{
		for (Instance* p = beginParent; p != NULL; p = p->parent)
		{
			if (p == newParent)
				break;
			if (newParent)
			{
				Instance* pp = newParent->parent;
				if (pp == p || p->isAncestorOf(pp))
					break;
			}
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
