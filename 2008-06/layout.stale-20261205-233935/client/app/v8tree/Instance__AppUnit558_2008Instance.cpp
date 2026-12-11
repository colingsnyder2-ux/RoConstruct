// =============================================================================
// Instance__AppUnit558_2008Instance.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/Instance__AppUnit558_2008Instance.cpp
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

#include "AppUnit558_2008/InstanceDescendantRemoving2008.h"
#include "v8xml/XmlElement.h"
#include <algorithm>
#ifdef NATIVE_APPUNIT558_PENDING
#include "v8datamodel/MergeBinder2008.h"  // IReferenceBinder (announceID slot 0)
#endif
#include <boost/bind.hpp>

namespace RBX
{
void Instance::setName(const std::string& value)
{
	if (name != value) {
		name = value;
		raisePropertyChanged(desc_Name);
	}
}

void Instance::onChildChanged(Instance* instance, const PropertyChanged& event)
{
	Instance* p = parent;
	if (p)
		p->onChildChanged(instance, event);
}

bool Instance::contains(const Instance* child) const
{
	for (; child != NULL; child = child->parent) {
		if (child == this)
			return true;
	}
	return false;
}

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

void Instance::onAddListener(Listener<Instance, DescendantAdded>* listener) const
{
	for_eachChild(RaiseDescendentAdded2(this, listener));
}

void Instance::onAddListener(Listener<Instance, ChildAdded>* listener) const
{
	if (children) {
		boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > c = children.read();
		std::vector<boost::shared_ptr<Instance> >::const_iterator end = c->end();
		std::vector<boost::shared_ptr<Instance> >::const_iterator iter = c->begin();
		for (; iter != end; ++iter)
			Notifier<Instance, ChildAdded>::raise(ChildAdded(iter->get()), listener);
	}
}

void Instance::onAncestorChanged(const AncestorChanged& event)
{
	typedef std::vector<boost::shared_ptr<Instance> >::const_iterator Iterator;
	if (children) {
		boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > r = children.read();
		for (Iterator it = r->begin(); it != r->end(); it++)
			(*it)->onAncestorChanged(event);
	}
	event_ancestryChanged.fire(this, shared_from(event.child));
	Notifier<Instance, AncestorChanged>::raise(event);
}

void Instance::onDescendentAdded(Instance* instance)
{
	if (Notifier<Instance, DescendantAdded>::hasListeners())
		Notifier<Instance, DescendantAdded>::raise(DescendantAdded(instance, instance->getParent()));
	event_descendentAdded.fire(this, shared_from(instance));
}

void Instance::onDescendentRemoving(const boost::shared_ptr<Instance>& instance)
{
	event_descendentRemoving.fire(this, instance);
	if (Notifier<Instance, DescendantRemoving>::hasListeners())
		Notifier<Instance, DescendantRemoving>::raise(DescendantRemoving(instance, shared_from(instance->parent)));
}

void Instance::readChildren(const XmlElement* element, IReferenceBinder& binder)
{
	if (element) {
		for (const XmlElement* current = element->findFirstChildByTag(tag_Item); current != NULL;
             current = element->findNextChildWithSameTag(current))
			readChild(current, binder);
	}
}

void Instance::readProperty(const XmlElement* propertyElement, IReferenceBinder& binder)
{
	const Name* value = NULL;
	if (const XmlAttribute* attribute = propertyElement->findAttribute(name_name)) {
		if (attribute->getValue(value)) {
			Reflection::PropertyIterator iter = findProperty(*value);
			if (iter != properties_end())
				(*iter).read(propertyElement, binder);
		}
	}
}

XmlElement* Instance::write()
{
	if (archivable) {
		if (getClassName() != Name::getNullName()) {
			XmlElement* element = new XmlElement(tag_Item);
			element->addAttribute(tag_class, &getClassName());
			element->addAttribute(name_referent, InstanceHandle(this));
			writeProperties(element->addChild(tag_Properties));
			writeChildren(element);
			return element;
		}
	}
	return new XmlElement(tag_External, InstanceHandle(this));
}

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

#ifdef NATIVE_APPUNIT558_PENDING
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

template class RBX::CopyOnWrite<std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > > >;
template class RBX::Reflection::SignalDescImpl<1,void __cdecl(boost::shared_ptr<RBX::Instance>)>;
template class RBX::Reflection::TSignalDesc<void __cdecl(boost::shared_ptr<RBX::Instance>)>;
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
template class RBX::Reflection::SignalDescImpl<1,void __cdecl(const RBX::Reflection::PropertyDescriptor*)>;
template class RBX::Reflection::TSignalDesc<void __cdecl(const RBX::Reflection::PropertyDescriptor*)>;
template class boost::signal1<void,const RBX::Reflection::PropertyDescriptor*,boost::last_value<void>,int,std::less<int>,boost::function<void __cdecl(const RBX::Reflection::PropertyDescriptor*),std::allocator<void> > >;
template class boost::function1<void,boost::shared_ptr<RBX::Instance>,std::allocator<void> >;
template class boost::shared_ptr<RBX::Instance>;
template class boost::shared_ptr<RBX::StandardOut>;
template class boost::shared_ptr<boost::signals::detail::basic_connection>;
template class boost::shared_ptr<boost::signals::detail::signal_base_impl>;
template class boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > > >;
template class boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > > const >;
template class boost::signal1<void,boost::shared_ptr<RBX::Instance>,boost::last_value<void>,int,std::less<int>,boost::function<void __cdecl(boost::shared_ptr<RBX::Instance>),std::allocator<void> > >;
template class std::_Tree<std::_Tmap_traits<boost::signals::detail::stored_group,std::list<boost::signals::detail::connection_slot_pair,std::allocator<boost::signals::detail::connection_slot_pair> >,boost::function2<bool,boost::signals::detail::stored_group,boost::signals::detail::stored_group,std::allocator<boost::function_base> >,std::allocator<std::pair<boost::signals::detail::stored_group const ,std::list<boost::signals::detail::connection_slot_pair,std::allocator<boost::signals::detail::connection_slot_pair> > > >,0> >;
template class std::_Vector_const_iterator<RBX::Reflection::PropertyDescriptor *,std::allocator<RBX::Reflection::PropertyDescriptor *> >;
template class std::_Vector_const_iterator<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > >;
template class std::list<boost::signals::detail::connection_slot_pair,std::allocator<boost::signals::detail::connection_slot_pair> >;
template class std::vector<RBX::Listener<RBX::Instance,RBX::AncestorChanged> *,std::allocator<RBX::Listener<RBX::Instance,RBX::AncestorChanged> *> >;
template class std::vector<RBX::Listener<RBX::Instance,RBX::DescendantAdded> *,std::allocator<RBX::Listener<RBX::Instance,RBX::DescendantAdded> *> >;
template class std::vector<RBX::Listener<RBX::Instance,RBX::DescendantRemoving> *,std::allocator<RBX::Listener<RBX::Instance,RBX::DescendantRemoving> *> >;
template class std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > >;

bool RBX::Instance::isDescendentOf(RBX::Instance const * node) const { Instance* p = parent; while (node != p) { if (!p) return false; p = p->parent; } return true; }
