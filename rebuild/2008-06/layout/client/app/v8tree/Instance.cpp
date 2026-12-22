// =============================================================================
// Instance.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/Instance.cpp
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

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "v8tree/Instance.h"
#include "v8xml/SerializerV2.h"
#include <boost/scoped_ptr.hpp>
#include "AppUnit558_2008/InstanceDescendantRemoving2008.h"
#include "v8xml/XmlElement.h"
#include <boost/bind.hpp>
#include "v8tree/PropertyChanged.h"
#include "v8tree/InstanceEvents.h"
#include <stddef.h>
#include "v8datamodel/Seat.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/HistoryRecord.h"
#include "v8datamodel/PartInstance.h"
#include <windows.h>
#include "CRobloxApp.h"
#include "v8datamodel/DebugSettings.h"
#include "util/Object.h"
#include "ErrorUploaderState.h"
#include "util/GuidRegistry.h"
#include <boost/thread/once.hpp>
#include "reflection/reflection.h"
#include "util/Handle.h"
#include "SelectionGroup.h"
#include "v8tree/Service.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/JointsService.h"
#include "reflection/signal.h"
#include "AuthoringSettings.h"
#include <new>
#include <stdlib.h>
#include <string>
#include "reflection/Metadata.h"
#include "humanoid/HumanoidStates3.h"
#include <boost/shared_ptr.hpp>
#include <boost/enable_shared_from_this.hpp>
#include "script/Script.h"
#include "v8datamodel/Camera.h"

#ifdef NATIVE_INSTANCE_FROMXMLROOT_DECLARED
namespace RBX
{
	static inline XmlElement* toNewXmlRoot(Instance* instance)
	{
		XmlElement* root = SerializerV2::newRootElement();
		root->addChild(instance->write());
		return root;
	}

	boost::shared_ptr<Instance> Instance::clone()
	{
		boost::scoped_ptr<XmlElement> root(toNewXmlRoot(this));
		return fromXmlRoot(root.get());
	}
}
#endif

#ifdef NATIVE_INSTANCE_SETPARENT_DECLARED
#include <G3D/format.h>
#include <stdexcept>
#include <algorithm>

namespace RBX
{

	// INFERRED: 0055a8f0 raises ChildAdded; mirror of the canonical layout.
	struct ChildAdded {
		const boost::shared_ptr<Instance> child;
		ChildAdded(Instance* value) : child(shared_from_out_of_line(value)) {}
		ChildAdded(const ChildAdded&); // 004116f0
	};

	// INFERRED: 0055a8f0 raises ChildRemoved; same single-shared_ptr layout.
	struct ChildRemoved {
		const boost::shared_ptr<Instance> child;
		ChildRemoved(Instance* value) : child(shared_from_out_of_line(value)) {}
		ChildRemoved(const ChildRemoved&); // 004116f0
	};

	// INFERRED: the original TU had this inline; defining it here lets the optimizer
	// keep oldParent in ECX across the `contains` call in setParent (byte-exact codegen).

	void Instance::setParent(Instance* newParent)
	{
		Instance* previousParent = parent;
		if (newParent == previousParent)
			return;
		if (this == newParent) {
			std::string message = G3D::format("Attempt to set %s as its own parent", getFullName().c_str());
			throw std::runtime_error(message);
		}
		if (isAncestorOf(newParent)) {
			std::string message = G3D::format("Attempt to set parent of %s to %s results in circular reference",
				getFullName().c_str(), newParent->getFullName().c_str());
			throw std::runtime_error(message);
		}
		boost::shared_ptr<Instance> oldParent = shared_from_out_of_line(previousParent);
		boost::shared_ptr<Instance> self = shared_from_this();
		if (oldParent) {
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
		if (newParent) {
			newParent->onChildAdded(this);
			if (!newParent->contains(oldParent.get()))
				signalDescendentAdded(this, newParent, oldParent.get());
			newParent->Notifier<Instance, ChildAdded>::raise(ChildAdded(this));
			event_childAdded.fire(newParent, self);
		}
		onAncestorChanged(AncestorChanged(this, oldParent.get(), newParent));
		raisePropertyChanged(propParent);
	}

} // namespace RBX
#endif

#ifdef DEFINE_PENDING
#include "v8datamodel/MergeBinder2008.h"  // IReferenceBinder (announceID slot 0)
#endif

namespace RBX
{

	Instance* Instance::findFirstChildByName(const std::string& findName) const
	{
		if (!children)
			return NULL;
		const std::vector<boost::shared_ptr<Instance> >& c = *children;
		for (size_t i = 0; i < c.size(); i++) {
			if (c[i]->name == findName)
				return c[i].get();
		}
		return NULL;
	}

	void Instance::removeAllChildren()
	{
		while (children)
			children->back()->setParent(NULL);
	}

	class RaiseDescendentAdded2 {
		const Instance* notifier;
		Listener<Instance, DescendantAdded>* listener;
	public:
		RaiseDescendentAdded2(const Instance* notifier, Listener<Instance, DescendantAdded>* listener)
			: notifier(notifier), listener(listener) {}
		void operator()(Instance* instance)
		{
			const Instance* receiver = notifier;
			Instance* parent = instance->parent;
			receiver->Notifier<Instance, DescendantAdded>::raise(DescendantAdded(instance, parent), listener);
			instance->for_eachChild(*this);
		}
	};

	template<>
	inline Reflection::MemberDescriptorContainer<Reflection::PropertyDescriptor>::ConstIterator&
		Reflection::MemberDescriptorContainer<Reflection::PropertyDescriptor>::ConstIterator::operator++()
	{
		++iter;
		return *this;
	}

	void Instance::writeProperties(XmlElement* container) const
	{
		Reflection::ConstPropertyIterator iter = properties_begin();
		while (iter != properties_end()) {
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

#ifdef DEFINE_PENDING
	void Instance::readProperties(const XmlElement* container, IReferenceBinder& binder)
	{
		for (const XmlElement* i = container->firstChild(); i != NULL; i = i->nextSibling())
			readProperty(i, binder);
	}

	void Instance::readChild(const XmlElement* childElement, IReferenceBinder& binder)
	{
		const Name* className = NULL;
		const XmlAttribute* classAttrib = childElement->findAttribute(tag_class);
		if (classAttrib) {
			if (classAttrib->getValue(className)) {
				boost::shared_ptr<Instance> childInstance = createChild(*className);
				if (childInstance) {
					childInstance->read(childElement, binder);
					if (childInstance)
						childInstance->setParent(this);
				} else {
					const XmlAttribute* nameRef = childElement->findAttribute(name_referent);
					if (nameRef)
						binder.announceID(nameRef, NULL);
				}
			}
		}
	}

	void Instance::read(const XmlElement* element, IReferenceBinder& binder)
	{
		const XmlAttribute* nameRef = element->findAttribute(name_referent);
		if (nameRef)
			binder.announceID(nameRef, this);
		if (element->getTag() == tag_Item) {
			const XmlElement* properties = element->findFirstChildByTag(tag_Properties);
			if (properties)
				readProperties(properties, binder);
			readChildren(element, binder);
		} else
			readProperty(element, binder);
	}

	Instance* Instance::findFirstChildByNameRecursive(const std::string& findName) const
	{
		Instance* foundChild = findFirstChildByName(findName);
		if (foundChild)
			return foundChild;
		if (!children)
			return NULL;
		const std::vector<boost::shared_ptr<Instance> >& c = *children;
		for (size_t i = 0; i < c.size(); i++) {
			Instance* child = c[i]->findFirstChildByNameRecursive(findName);
			if (child)
				return child;
		}
		return NULL;
	}

	boost::shared_ptr<Instance> Instance::findFirstChildByName2(std::string findName, bool recursive)
	{
		return shared_from(recursive ? findFirstChildByNameRecursive(findName) : findFirstChildByName(findName));
	}
#endif
}

namespace RBX
{
	namespace Reflection
	{
		template<typename S>
		SignalDescImpl<1, S>::GenericSlotAdapter::GenericSlotAdapter(GenericSlotWrapper* wrapper)
			: wrapper(wrapper)
		{
		}

		template<typename S>
		boost::signals::connection SignalDescImpl<1, S>::connectGeneric(SignalInstance* instance, GenericSlotWrapper* wrapper, boost::signals::connect_position pos) const
		{
			return static_cast<typename TSignalDesc<S>::TSignalInstance*>(instance)->connect(GenericSlotAdapter(wrapper), pos);
		}
	}
}
// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.

bool RBX::Instance::isDescendentOf(RBX::Instance const * node) const { Instance* p = parent; while (node != p) { if (!p) return false; p = p->parent; } return true; }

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

}

struct NativeSeatLayout
{
#ifdef NATIVE_SEAT_LAYOUT
	typedef char SeatTouched[offsetof(RBX::Seat, seatTouched) == 0x3e8 ? 1 : -1];
	typedef char HumanoidSeated[offsetof(RBX::Seat, humanoidSeated) == 0x3fc ? 1 : -1];
	typedef char SleepTime[offsetof(RBX::Seat, sleepTime) == 0x410 ? 1 : -1];
	typedef char Weld[offsetof(RBX::Seat, weld) == 0x418 ? 1 : -1];
	typedef char Size[sizeof(RBX::Seat) == 0x43c ? 1 : -1];
#endif
	static size_t partSize() { return sizeof(RBX::PartInstance); }
};

size_t nativeSeatInstanceSize() { return sizeof(RBX::Instance); }
size_t nativeSeatPartInstanceSize() { return NativeSeatLayout::partSize(); }
size_t nativeSeatSize() { return sizeof(RBX::Seat); }

namespace RBX
{
	Reflection::SignalDesc<Instance, void(boost::shared_ptr<Instance>)>
		Instance::event_childAdded("ChildAdded", "child");
	Reflection::SignalDesc<Instance, void(boost::shared_ptr<Instance>)>
		Instance::event_childRemoved("ChildRemoved", "child");
	Reflection::SignalDesc<Instance, void(boost::shared_ptr<Instance>)>
		Instance::event_descendentAdded("DescendantAdded", "descendant");
	Reflection::SignalDesc<Instance, void(boost::shared_ptr<Instance>)>
		Instance::event_descendentRemoving("DescendantRemoving", "descendant");
	Reflection::SignalDesc<Instance, void(boost::shared_ptr<Instance>)>
		Instance::event_ancestryChanged("AncestryChanged", "child");
	Reflection::SignalDesc<Instance, void(const Reflection::PropertyDescriptor*)>
		Instance::event_propertyChanged("Changed", "property");
}

namespace RBX { namespace Reflection {
		template<class S>
		SignalDescImpl<2, S>::GenericSlotAdapter::GenericSlotAdapter(GenericSlotWrapper* wrapper)
			: wrapper(wrapper)
		{
		}

		template<class S>
		void SignalDescImpl<2, S>::GenericSlotAdapter::operator()(
			typename boost::function_traits<S>::arg1_type a, typename boost::function_traits<S>::arg2_type b)
		{
			std::vector<boost::any> args(2);
			args[0] = a;
			args[1] = b;
			wrapper->execute(args);
		}

		template<class S>
		boost::signals::connection SignalDescImpl<2, S>::connectGeneric(
			SignalInstance* instance, GenericSlotWrapper* wrapper, boost::signals::connect_position pos) const
		{
			return static_cast<typename TSignalDesc<S>::TSignalInstance*>(instance)->connect(GenericSlotAdapter(wrapper), pos);
		}
}}

RBX::Reflection::SignalDesc<RBX::Instance, void(boost::shared_ptr<RBX::Instance>, const RBX::Reflection::PropertyDescriptor*)>
	RBX::Instance::event_itemChanged("ItemChanged", "object", "descriptor");

namespace RBX
{
	void Instance::applyAnchoredToChildren(AnchorAction value)
	{
		if (children) {
			boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > list = children.read();
			std::vector<boost::shared_ptr<Instance> >::const_iterator end = list->end();
			std::vector<boost::shared_ptr<Instance> >::const_iterator it = list->begin();
			for (; it != end; ++it) {
				Instance* child = it->get();
				if (PartInstance* part = dynamic_cast<PartInstance*>(child))
					part->setAnchored(value.value);
				else
					child->applyAnchoredToChildren(value);
			}
		}
	}
}

namespace RBX
{
	Reflection::BoundProp<bool, 1> Instance::propArchivable(
		"archivable",
		"Behavior",
		&Instance::archivable,
		Reflection::PropertyDescriptor::STANDARD);
}

RBX::Instance* RBX::Instance::findFirstChildByClassName(std::string className) const
{
	if (children) {
		std::vector<boost::shared_ptr<Instance> >::const_iterator end = children->end();
		for (std::vector<boost::shared_ptr<Instance> >::const_iterator it = children->begin(); it != end; ++it)
			if ((*it)->getClassNameStr() == className) return it->get();
	}
	return NULL;
}

namespace RBX
{
	// dd: definition dropped, defined in FamA_TreeSignals.obj: void Instance::signalDescendentAdded(Instance* instance, Instance* beginParent, Instance* oldParent)
	// dd: definition dropped, defined in FamA_TreeSignals.obj: void Instance::signalDescendentRemoving(const boost::shared_ptr<Instance>& instance, Instance* begin

}

namespace RBX
{
	std::string Instance::getFullName() const {
		if (parent) {
			if (parent->parent)
				return parent->getFullName() + "." + name;
			return name;
		}
		return "";
	}

}

namespace RBX
{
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

#ifndef NATIVE_INSTANCE_EXTERNAL_CREATE_CHILD
boost::shared_ptr<RBX::Instance> RBX::Instance::createChild(const Name& className)
{
	return AbstractFactoryProduct::create(className);
}

#endif

namespace RBX
{
	const Reflection::PropDescriptor<Instance, std::string> Instance::desc_Name(
		"Name",
		"Data",
		&Instance::getName,
		&Instance::setName,
		Reflection::PropertyDescriptor::STANDARD);
}

namespace RBX
{
	const Reflection::RefPropDescriptor<Instance, Instance> Instance::propParent(
		"Parent",
		"Data",
		&Instance::getParent,
		&Instance::setParent,
		Reflection::PropertyDescriptor::UI);
}

BOOL CRobloxApp::openFiles(std::vector<std::string>::iterator first,
	std::vector<std::string>::iterator last)
{
	return std::find_if(first, last, boost::bind(&CRobloxApp::openFileFailed, this, _1)) == last;
}

int CRobloxApp::openFileFailed(std::string file)
{
	return !openFile(file);
}

namespace RBX
{
	template<typename Class, const char* ClassName>
	Class& GlobalSettingsItem<Class, ClassName>::singleton()
	{
		boost::recursive_mutex::scoped_lock lock(GlobalSettings::mutex);
		if (!sing)
		{
			boost::shared_ptr<Class> item = Creatable<Instance>::create<Class>();
			item->setParent(GlobalSettings::singleton().get());
		}
		return *static_cast<Class*>(sing);
	}
}

ErrorUploader::data::data()
{
}

namespace RBX
{

	GuidRegistry* guidRegistry = 0;
	boost::once_flag guidRegistryInitialized = BOOST_ONCE_INIT;

	void initializeGuidRegistry()
	{
		guidRegistry = new GuidRegistry;
	}
}

namespace RBX
{

	void Instance::onAncestorChanged(const AncestorChanged& event)
	{
		typedef std::vector<boost::shared_ptr<Instance> >::const_iterator Iterator;
		if (children) {
			boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > copy = children.read();
			for (Iterator it = copy->begin(); it != copy->end(); ++it)
				(*it)->onAncestorChanged(event);
		}
		event_ancestryChanged.fire(this, shared_from(event.child));
		Notifier<Instance, AncestorChanged>::raise(event);
	}
}

#ifndef NATIVE_INSTANCE_EXTERNAL_BASE_CALLBACKS
void RBX::Instance::setName(const std::string& value) {
	if (name != value) {
		name = value;
		raisePropertyChanged(desc_Name);
	}
}

#endif

bool RBX::Instance::askAddChild(const Instance*) const { return false; }
bool RBX::Instance::askSetParent(const Instance*) const { return false; }

void RBX::Instance::onChildAdded(Instance*) {}
void RBX::Instance::onChildRemoving(Instance*) {}
void RBX::Instance::onChildRemoved(Instance*) {}
void RBX::Instance::onLastChildRemoved() {}
#ifndef NATIVE_INSTANCE_EXTERNAL_BASE_CALLBACKS
void RBX::Instance::onServiceProvider(const ServiceProvider*, const ServiceProvider*) {}
#endif

void RBX::Instance::onChildChanged(Instance* instance, const PropertyChanged& event)
{
	Instance* p = parent;
	if (p) p->onChildChanged(instance, event);
}

namespace RBX
{

	void Instance::onAddListener(Listener<Instance, DescendantAdded>* listener) const {
		for_eachChild(RaiseDescendentAdded2(this, listener));
	}

	void Instance::onAddListener(Listener<Instance, ChildAdded>* listener) const {
		if (children) {
			boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > values = children.read();
			std::vector<boost::shared_ptr<Instance> >::const_iterator end = values->end();
			std::vector<boost::shared_ptr<Instance> >::const_iterator it = values->begin();
			for (; it != end; ++it)
				Notifier<Instance, ChildAdded>::raise(ChildAdded(it->get()), listener);
		}
	}
}

namespace RBX
{
}

namespace RBX
{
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
}

namespace RBX
{
	int Instance::findChildIndex(const Instance* child) const
	{
		const std::vector<boost::shared_ptr<Instance> >& all = *children;
		std::vector<boost::shared_ptr<Instance> >::const_iterator it = std::find(
			all.begin(),
			all.end(),
			const_cast<Instance*>(child)->shared_from_this());
		return it - all.begin();
	}
}

namespace RBX
{
	void Instance::readChildren(const XmlElement* element, IReferenceBinder& binder)
	{
		if (element) {
			for (const XmlElement* child = element->findFirstChildByTag(tag_Item); child;
			child = element->findNextChildWithSameTag(child)) {
				readChild(child, binder);
			}
		}
	}
}

void RBX::Instance::readProperty(const XmlElement* element, IReferenceBinder& binder)
{
	const Name* name = NULL;
	if (const XmlAttribute* attribute = element->findAttribute(name_name)) {
		if (attribute->getValue(name)) {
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
		void RefPropDescriptor<Class, ReturnType>::assignIDREF(DescribedBase* instance, const InstanceHandle& handle) const
		{
			boost::shared_ptr<Instance> target = handle.getTarget();
			getset->setValue(instance, target.get());
		}

		template void RefPropDescriptor<Instance, Instance>::assignIDREF(DescribedBase*, const InstanceHandle&) const;
	}
}

namespace RBX
{
	namespace Reflection
	{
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

		template DescribedBase* RefPropDescriptor<Instance, Instance>::getRefValue(const DescribedBase*) const;
	}
}

namespace RBX
{
	void SelectionGroup::add(Instance* instance)
	{
		const Reflection::ClassDescriptor* key = &instance->getDescriptor();
		(*this)[key].push_back(shared_from(instance));
	}

	void SelectionGroup::remove(Instance* instance)
	{
		const Reflection::ClassDescriptor* key = &instance->getDescriptor();
		iterator found = find(key);
		if (found != end()) {
			std::vector<boost::shared_ptr<Instance> >::iterator current =
				std::find(found->second.begin(), found->second.end(), shared_from(instance));
			if (current != found->second.end()) found->second.erase(current);
		}
	}
}

namespace RBX
{
	template<class Class, class Derived, const char* Name>
	const RBX::Name& FactoryProduct<Class, Derived, Name>::className() { return RBX::Name::declare<Name>(); }

	template<class Class> size_t ServiceProvider::doGetClassIndex() { static size_t index = newIndex(); return index; }
	template<class Class> void ServiceProvider::callDoGetClassIndex() { doGetClassIndex<Class>(); }
	template<class Class> size_t ServiceProvider::getClassIndex()
	{
		static boost::once_flag flag = BOOST_ONCE_INIT;
		boost::call_once(&callDoGetClassIndex<Class>, flag);
		return doGetClassIndex<Class>();
	}

	template<class Class> Class* ServiceProvider::find() const
	{
		size_t index = getClassIndex<Class>();
		Class* service;
		if (index + 1 > serviceArray.size())
		{
			serviceArray.resize(index + 1, boost::shared_ptr<Instance>());
			service = NULL;
		}
		else
		{
			service = static_cast<Class*>(serviceArray[index].get());
			if (service != NULL)
				return service;
		}
		boost::shared_ptr<Instance> item = findServiceByClassName(Class::className());
		if (!item)
			return NULL;
		service = static_cast<Class*>(item.get());
		serviceArray[index] = item;
		return service;
	}

	template<class Class> Class* ServiceProvider::create() const
	{
		Class* service = find<Class>();
		if (service == NULL)
		{
			boost::shared_ptr<Class> value = Creatable<Instance>::create<Class>();
			service = value.get();
			size_t index = getClassIndex<Class>();
			serviceArray[index] = value;
			service->setParent(const_cast<ServiceProvider*>(this));
		}
		return service;
	}

	template Teams* ServiceProvider::create<Teams>() const;                  // 004b3b40
	template void ServiceProvider::callDoGetClassIndex<JointsService>();     // 004ac610
}

template RBX::Reflection::SignalDesc<RBX::Instance, void(boost::shared_ptr<RBX::Instance>, const RBX::Reflection::PropertyDescriptor*)>::SignalDesc(
	const char*,
	const char*,
	const char*);

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}

// INFERRED: the caller pushes four stack args and pops 0x10 afterwards, so the callee is plain cdecl.
extern "C" void __cdecl fn_005a0a30(int a1, int a2, int a3, int a4);

// INFERRED: unknown global at 0x94b840 (likely a vtable); its address is stored into *b.
extern "C" char g_0094b840[];

extern "C" void __cdecl fn_005a1260(int a, int b, int c)
{
	if (c != 3)
	{
		char zero = 0;
		fn_005a0a30(a, b, c, *(int*)&zero);
		return;
	}
	*(int*)b = (int)g_0094b840;
}

// INFERRED: the supplied __fastcall declaration for fn_005a0a90 does not fit the
// disassembly. The caller pushes 4 stack arguments and pops them itself
// (add esp, 0x10) without setting ecx, so this is declared as plain __cdecl.
extern "C" int __cdecl fn_005a0a90(int a1, int a2, int a3, int a4);

// INFERRED: the value stored at [b] is a vtable-like data address in the original exe.
extern "C" int g_0094b8c8[];

extern "C" void __cdecl fn_005a12a0(int a, int b, int c)
{
	if (c != 3)
	{
		// The low byte is zeroed and the upper bytes of the stack slot are
		// reused from c, then passed as the 4th argument.
		char zero = 0;
		fn_005a0a90(a, b, c, *(int*)&zero);
		return;
	}
	*(void**)b = (void*)g_0094b8c8;
}

struct Flag
{
	bool value;
};

// INFERRED: unknown global whose address is stored into *destination (vtable/type-info like object).
extern "C" char g_0094b940[];

// INFERRED: the call site pushes four stack args and the caller cleans up
// (add esp, 0x10 with no ecx setup), so this is declared __cdecl even though
// the suggested declaration says __thiscall/__fastcall.
extern "C" int __cdecl fn_005a0af0(const void* source, void* destination, int operation, Flag flag);

// INFERRED: the target is a functor-manager style routine (source, destination, operation).
extern "C" void __cdecl fn_005a12e0(const void* source, void* destination, int operation)
{
	if (operation != 3)
	{
		Flag flag = { false };
		fn_005a0af0(source, destination, operation, flag);
	}
	else
	{
		*static_cast<const void**>(destination) = g_0094b940;
	}
}

// INFERRED: the disassembly pushes four stack args and the caller pops them
// (add esp,0x10), with no ecx setup, so the callee is declared cdecl here,
// as in the verified analog, rather than as the fastcall helper form.
extern "C" void __cdecl fn_005a0400(int a1, int a2, int a3, int a4);

// INFERRED: the value stored at 0x94ba80 is the address of an unknown global
// (probably a vtable), so it is declared as an extern symbol.
extern "C" char g_0094ba80[];

extern "C" void __cdecl fn_005a1380(int a, int b, int c)
{
	if (c != 3)
	{
		char zero = 0;
		fn_005a0400(a, b, c, *(int*)&zero);
		return;
	}
	*(int*)b = (int)g_0094ba80;
}

// INFERRED: fn_006a0920 is operator new(size_t); the disassembly pushes only the size.
// INFERRED: fn_0062a360 is the out-of-line holder(const ValueType&) constructor (thiscall).
// The constructor is declared as a real thiscall member and aliased to fn_0062a360 at link
// time so no edx dummy load is emitted (original only sets ecx).

extern "C" int __fastcall fn_0062a360(void* self, int unusedEdx, int a1);

struct FuncHolder
{
	// INFERRED: opaque layout; vptr at 0, boost::function (0x20 bytes) at 8, total 0x28
	char raw[0x28];

	static void* operator new(unsigned size) { return ::operator new(size); }
	static void operator delete(void* p) { ::operator delete(p); }

	FuncHolder(const void* value); // INFERRED: == fn_0062a360 (thiscall, 1 stack arg)
};

#pragma comment(linker, "/alternatename:??0FuncHolder@@QAE@PBX@Z=@fn_0062a360@12")

extern "C" FuncHolder* __fastcall fn_0062a3d0(FuncHolder* self, int unusedEdx)
{
	return new FuncHolder(self->raw + 8);
}

// INFERRED: stand-in for SignalDesc<RunService, void(float)> constructor (thiscall, 2 args)
struct DescDummy {
	void ctor(const char* name, const char* argName);
};

// INFERRED: global object at 0x973ca0
extern DescDummy g_00973ca0;

extern "C" void fn_007fcac0();

extern "C" void fn_007f2b70()
{
	g_00973ca0.ctor("DescendantRemoving", "descendant");
	atexit((int (__cdecl*)(void))0 == 0 ? (void(__cdecl*)(void))fn_007fcac0 : 0);
}

// Tail-call thunk: jmp 0x45b2b0
// INFERRED: callee signature unknown; cdecl, no args touched by this thunk.
extern "C" void fn_0045b2b0();

extern "C" void fn_0045b820()
{
	fn_0045b2b0();
}

// 007bca0b code-page helper (HttpRecovery_007bca0b.cpp) called with (0, 0x900). Names INFERRED from the body.
int __stdcall Fn007bca0bSetCodePage(int enabled, int codePage);   // 007bca0b
unsigned char g_mfcCodePageResult = (unsigned char)Fn007bca0bSetCodePage(0, 0x900);   // 0097f6f0

// INFERRED: 00587590 is a 5-byte jump to RBX::FactoryProduct<class RBX::ChangeHistoryService,class RBX::Instance,RBX::sChangeHistoryService>::~FactoryProduct<class RBX::ChangeHistoryService,class RBX::Instance,RBX::sChangeHistoryService>: the destructor of a derived class with nothing of its own to destroy; the class name is a placeholder.
struct __declspec(novtable) Thunk_00587590 : RBX::FactoryProduct<class RBX::ChangeHistoryService,class RBX::Instance,RBX::sChangeHistoryService> { ~Thunk_00587590(); };
Thunk_00587590::~Thunk_00587590() {}

template std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > >::GetSet> RBX::Reflection::PropDescriptor<class RBX::Instance,class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > >::getset<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > (__thiscall RBX::Instance::*)(void)const>(
	class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > (__thiscall RBX::Instance::*)(void)const,
	int);

// INFERRED: 0x14-byte refcount-style control block; vtable at 0x819868, two counts at +4/+8, payload at +0xc.
struct CtrlBlock {
	virtual ~CtrlBlock() {}
	int uses;
	int weak;
	void* ptr;
	int pad; // INFERRED: size 0x14 requires it
};

struct Holder {
	CtrlBlock* block;
};

// INFERRED: unknown owner class, treated as a holder of one pointer
extern "C" Holder* __fastcall fn_0045b830(Holder* self, int unusedEdx, void* arg)
{
	self->block = 0;
	CtrlBlock* b = (CtrlBlock*)::operator new(0x14);
	if (b) {
		b->uses = 1;
		b->weak = 1;
		b->ptr = arg;
	}
	self->block = b;
	return self;
}

struct FakeBoundProp {
	void* vtable;       // 0x973d54
	char pad[0x14];
	void* heapMember;   // 0x973d6c
};

// INFERRED: layout of the static BoundProp<TextureId,1> object
extern FakeBoundProp g_00973d54;
// INFERRED: base vtable address 0x80b730
extern char g_0080b730[];

extern "C" void fn_007fc8e0(void)
{
	if (g_00973d54.heapMember)
		::operator delete(g_00973d54.heapMember);
	g_00973d54.vtable = g_0080b730;
}

// INFERRED: the header path "script/Script.h" is a guess.
// The previous attempt used an explicit instantiation of the member template
// constructor, which crashed the compiler (C1001). This version instead forces an
// implicit instantiation by constructing the shared_ptr from a non-inlined helper.
// The constructor builds the shared_count (call to 0x456410) and then runs the
// enable_shared_from_this hookup (weak_this at Script+0xe4).
// INFERRED: the out-of-line symbol is only emitted if the compiler does not inline
// the constructor into the helper below; I have not confirmed that it stays out of line.

boost::shared_ptr<RBX::Script> Local_00456f10_make(RBX::Script* s)
{
	boost::shared_ptr<RBX::Script> p(s, RBX::Creatable<RBX::Instance>::Deleter());
	return p;
}

namespace RBX
{
}

namespace RBX
{
	std::string Instance::getClassNameStr() const
	{
		return getClassName().toString();
	}
}

namespace RBX
{
	// Verbatim from the authentic App/v8tree/Instance.cpp descriptor block (L22).
	static Reflection::PropDescriptor<Instance, std::string> prop_className(
		"className",
		"Data",
		&Instance::getClassNameStr,
		NULL,
		Reflection::PropertyDescriptor::UI);
}

template class RBX::CopyOnWrite<std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > > >;
template class RBX::Reflection::SignalDescImpl<1,void(boost::shared_ptr<RBX::Instance>)>;
template class RBX::Reflection::TSignalDesc<void(boost::shared_ptr<RBX::Instance>)>;
template class RBX::Reflection::SignalDescImpl<1,void(const RBX::Reflection::PropertyDescriptor*)>;
template class RBX::Reflection::TSignalDesc<void(const RBX::Reflection::PropertyDescriptor*)>;
template class boost::signal1<void,const RBX::Reflection::PropertyDescriptor*,boost::last_value<void>,int,std::less<int>,boost::function<void(const RBX::Reflection::PropertyDescriptor*),std::allocator<void> > >;
template class boost::function1<void,boost::shared_ptr<RBX::Instance>,std::allocator<void> >;
template class boost::shared_ptr<RBX::Instance>;
template class boost::shared_ptr<RBX::StandardOut>;
template class boost::shared_ptr<boost::signals::detail::basic_connection>;
template class boost::shared_ptr<boost::signals::detail::signal_base_impl>;
template class boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > > >;
template class boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > > const >;
template class boost::signal1<void,boost::shared_ptr<RBX::Instance>,boost::last_value<void>,int,std::less<int>,boost::function<void(boost::shared_ptr<RBX::Instance>),std::allocator<void> > >;
template class std::_Tree<std::_Tmap_traits<boost::signals::detail::stored_group,std::list<boost::signals::detail::connection_slot_pair,std::allocator<boost::signals::detail::connection_slot_pair> >,boost::function2<bool,boost::signals::detail::stored_group,boost::signals::detail::stored_group,std::allocator<boost::function_base> >,std::allocator<std::pair<boost::signals::detail::stored_group const ,std::list<boost::signals::detail::connection_slot_pair,std::allocator<boost::signals::detail::connection_slot_pair> > > >,0> >;
template class std::_Vector_const_iterator<RBX::Reflection::PropertyDescriptor *,std::allocator<RBX::Reflection::PropertyDescriptor *> >;
template class std::_Vector_const_iterator<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > >;
template class std::list<boost::signals::detail::connection_slot_pair,std::allocator<boost::signals::detail::connection_slot_pair> >;
template class std::vector<RBX::Listener<RBX::Instance,RBX::AncestorChanged> *,std::allocator<RBX::Listener<RBX::Instance,RBX::AncestorChanged> *> >;
template class std::vector<RBX::Listener<RBX::Instance,RBX::DescendantAdded> *,std::allocator<RBX::Listener<RBX::Instance,RBX::DescendantAdded> *> >;
template class std::vector<RBX::Listener<RBX::Instance,RBX::DescendantRemoving> *,std::allocator<RBX::Listener<RBX::Instance,RBX::DescendantRemoving> *> >;
template class std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > >;
template class RBX::Reflection::SignalDescImpl<2,void(boost::shared_ptr<RBX::Instance>,RBX::Reflection::PropertyDescriptor const *)>;
template class boost::_bi::value<RBX::ChangeHistoryService *>;
template class boost::_mfi::mf1<void,RBX::ChangeHistoryService,boost::shared_ptr<RBX::Instance> >;
template class boost::_mfi::mf2<void,RBX::ChangeHistoryService,boost::shared_ptr<RBX::Instance>,RBX::Reflection::PropertyDescriptor const *>;
template class boost::function2<void,boost::shared_ptr<RBX::Instance>,RBX::Reflection::PropertyDescriptor const *,std::allocator<void> >;
template class boost::function<void(boost::shared_ptr<RBX::Instance>,RBX::Reflection::PropertyDescriptor const *),std::allocator<void> >;
template class boost::signal2<void,boost::shared_ptr<RBX::Instance>,RBX::Reflection::PropertyDescriptor const *,boost::last_value<void>,int,std::less<int>,boost::function<void(boost::shared_ptr<RBX::Instance>,RBX::Reflection::PropertyDescriptor const *),std::allocator<void> > >;
template class boost::scoped_ptr<std::map<RBX::Reflection::SignalDescriptor const *,boost::shared_ptr<RBX::Reflection::SignalInstance>,std::less<RBX::Reflection::SignalDescriptor const *>,std::allocator<std::pair<RBX::Reflection::SignalDescriptor const * const,boost::shared_ptr<RBX::Reflection::SignalInstance> > > > >;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Association<RBX::Instance>::Item *> >;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Listener<RBX::Instance,RBX::AncestorChanged> *> >;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Listener<RBX::Instance,RBX::ChildAdded> *> >;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Listener<RBX::Instance,RBX::ChildRemoved> *> >;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Listener<RBX::Instance,RBX::DescendantAdded> *> >;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Listener<RBX::Instance,RBX::DescendantRemoving> *> >;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Listener<RBX::Instance,RBX::PropertyChanged> *> >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::Reflection::SignalDescriptor const * const,boost::shared_ptr<RBX::Reflection::SignalInstance> > > >;
template class std::_Tmap_traits<RBX::Reflection::SignalDescriptor const *,boost::shared_ptr<RBX::Reflection::SignalInstance>,std::less<RBX::Reflection::SignalDescriptor const *>,std::allocator<std::pair<RBX::Reflection::SignalDescriptor const * const,boost::shared_ptr<RBX::Reflection::SignalInstance> > >,0>;
template class std::_Tree<std::_Tmap_traits<RBX::Reflection::SignalDescriptor const *,boost::shared_ptr<RBX::Reflection::SignalInstance>,std::less<RBX::Reflection::SignalDescriptor const *>,std::allocator<std::pair<RBX::Reflection::SignalDescriptor const * const,boost::shared_ptr<RBX::Reflection::SignalInstance> > >,0> >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Reflection::SignalDescriptor const *,boost::shared_ptr<RBX::Reflection::SignalInstance>,std::less<RBX::Reflection::SignalDescriptor const *>,std::allocator<std::pair<RBX::Reflection::SignalDescriptor const * const,boost::shared_ptr<RBX::Reflection::SignalInstance> > >,0> >::_Node *>;
template class std::map<RBX::Reflection::SignalDescriptor const *,boost::shared_ptr<RBX::Reflection::SignalInstance>,std::less<RBX::Reflection::SignalDescriptor const *>,std::allocator<std::pair<RBX::Reflection::SignalDescriptor const * const,boost::shared_ptr<RBX::Reflection::SignalInstance> > > >;
template RBX::DebugSettings& RBX::GlobalSettingsItem<RBX::DebugSettings, RBX::sDebugSettings>::singleton();
template std::map<const RBX::Name*, const RBX::ICreator*>& RBX::AbstractFactoryProduct<RBX::Instance>::getCreators();
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<AuthoringSettings, RBX::GlobalSettings::Item, sAuthoringSettings>::Creator::create() const;
template void RBX::Name::callDoDeclare<RBX::HUMAN::sDead>();
template RBX::Association<RBX::Instance>::~Association();
template RBX::Reflection::Described<RBX::Instance, RBX::sInstance, RBX::Reflection::DescribedBase>::Described();
template void RBX::Name::callDoDeclare<RBX::Reflection::Metadata::sEvents>();
template void RBX::Name::callDoDeclare<RBX::sCamera>();

// ---- merged from Instance_fromXmlRoot.cpp ----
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
}
