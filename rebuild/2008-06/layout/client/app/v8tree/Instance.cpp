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

#include "v8tree/Instance.h"
#include "v8xml/SerializerV2.h"
#include <boost/scoped_ptr.hpp>

#ifdef NATIVE_INSTANCE_FROMXMLROOT_DECLARED
namespace RBX
{
// INFERRED: the donor's inline Instance::toNewXmlRoot(Instance*) (openrbx v8tree/Instance.cpp), file-local because the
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
bool Instance::contains(const Instance* child) const
{
	while (child) {
		if (child == this)
			return true;
		child = child->parent;
	}
	return false;
}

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

namespace RBX
{
bool Instance::canAddChild(const Instance* child) const
{
	if (child->contains(this)) return false;
	if (child->parent == this) return false;
	if (askAddChild(child)) return true;
	if (child->askSetParent(this)) return true;
	return false;
}

bool Instance::canSetParent(const Instance* newParent) const
{
	return !newParent || newParent->canAddChild(this);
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

#include "v8xml/XmlElement.h"

namespace RBX
{
XmlElement* Instance::write() {
	if (archivable && getClassName() != Name::getNullName()) {
		XmlElement* element = new XmlElement(tag_Item);
		element->addAttribute(tag_class, &getClassName());
		element->addAttribute(name_referent, InstanceHandle(this));
		writeProperties(element->addChild(tag_Properties));
		writeChildren(element);
		return element;
	}
	return new XmlElement(tag_External, InstanceHandle(this));
}

void Instance::writeChildren(XmlElement* container) {
	if (children) {
		const std::vector<boost::shared_ptr<Instance> >& list = *children;
		for (std::vector<boost::shared_ptr<Instance> >::const_iterator it = list.begin(); it != list.end(); ++it) {
			XmlElement* element = (*it)->write();
			if (element) container->pushBackChild(element);
		}
	}
}
}

#include <stddef.h>
#include "v8datamodel/Seat.h"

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

#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/HistoryRecord.h"
#include <boost/bind.hpp>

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

void RBX::ChangeHistoryService::start()
{
	current = new HistoryRecord(this);
	forward = history.end();
	backward = history.begin();
	context->visitDescendents(boost::bind(&ChangeHistoryService::onHistoryAdded, this, _1));
	if (enabled) {
		commit("base");
		while (history.size() > 1) mergeFirst();
	}
	connectionAdded = Instance::event_descendentAdded.connect(context, boost::bind(&ChangeHistoryService::onHistoryAdded, this, _1), 10);
	connectionRemoved = Instance::event_descendentRemoving.connect(
		context,
		boost::bind(&ChangeHistoryService::onHistoryRemoving, this, _1),
		10);
	connectionChanged = Instance::event_itemChanged.connect(
		context,
		boost::bind(&ChangeHistoryService::onHistoryChanged, this, _1, _2),
		10);
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class RBX::Reflection::SignalDescImpl<2,void __cdecl(boost::shared_ptr<RBX::Instance>,RBX::Reflection::PropertyDescriptor const *)>;
template class boost::_bi::value<RBX::ChangeHistoryService *>;
template class boost::_mfi::mf1<void,RBX::ChangeHistoryService,boost::shared_ptr<RBX::Instance> >;
template class boost::_mfi::mf2<void,RBX::ChangeHistoryService,boost::shared_ptr<RBX::Instance>,RBX::Reflection::PropertyDescriptor const *>;
template class boost::function2<void,boost::shared_ptr<RBX::Instance>,RBX::Reflection::PropertyDescriptor const *,std::allocator<void> >;
template class boost::function<void __cdecl(boost::shared_ptr<RBX::Instance>,RBX::Reflection::PropertyDescriptor const *),std::allocator<void> >;
template class boost::signal2<void,boost::shared_ptr<RBX::Instance>,RBX::Reflection::PropertyDescriptor const *,boost::last_value<void>,int,std::less<int>,boost::function<void __cdecl(boost::shared_ptr<RBX::Instance>,RBX::Reflection::PropertyDescriptor const *),std::allocator<void> > >;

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

#include "v8datamodel/PartInstance.h"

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

bool RBX::Instance::canAcceptChildren(std::vector<boost::shared_ptr<Instance> >::const_iterator first,
                                      std::vector<boost::shared_ptr<Instance> >::const_iterator last)
{
	for (; first != last; ++first) {
		Instance* child = first->get();
		if (!child || child->contains(this) || child->getParent() == this ||
			(!askAddChild(child) && !child->askSetParent(this)))
			return false;
	}
	return true;
}

#include "v8tree/InstanceEvents.h"

namespace RBX
{
class RaiseDescendentAdded2 {
	const Instance* notifier;
	Listener<Instance, DescendantAdded>* listener;
public:
	RaiseDescendentAdded2(const Instance* notifier, Listener<Instance, DescendantAdded>* listener)
		: notifier(notifier), listener(listener) {}
	void operator()(Instance* instance) {
		const Instance* receiver = notifier;
		Instance* parent = instance->parent;
		receiver->Notifier<Instance, DescendantAdded>::raise(DescendantAdded(instance, parent), listener);
		instance->for_eachChild(*this);
	}
};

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
struct DescendantRemoving {
	const boost::shared_ptr<Instance> instance;
	const boost::shared_ptr<Instance> parent;
	DescendantRemoving(const boost::shared_ptr<Instance>& value, const boost::shared_ptr<Instance>& owner)
		: instance(value), parent(owner) {}
};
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
	void Instance::signalDescendentAdded(Instance* instance, Instance* beginParent, Instance* oldParent)
	{
		for (Instance* parent = beginParent; parent != NULL; parent = parent->getParent())
		{
			if (parent == oldParent || parent->isAncestorOf(oldParent))
				break;

			parent->onDescendentAdded(instance);
		}

		boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > c = instance->children.read();

		if (c)
		{
			for (std::vector<boost::shared_ptr<Instance>>::const_iterator iter = c->begin(); iter != c->end(); iter++)
			{
				signalDescendentAdded((*iter).get(), beginParent, oldParent);
			}
		}
	}

	void Instance::signalDescendentRemoving(const boost::shared_ptr<Instance>& instance, Instance* beginParent, Instance* newParent)
	{
		for (Instance* parent = beginParent; parent != NULL; parent = parent->getParent())
		{
			if (parent == newParent || parent->isAncestorOf(newParent))
				break;

			parent->onDescendentRemoving(instance);
		}

		boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > c = instance->children.read();

		if (c)
		{
			for (std::vector<boost::shared_ptr<Instance>>::const_iterator iter = c->begin(); iter != c->end(); iter++)
			{
				signalDescendentRemoving((*iter), beginParent, newParent);
			}
		}
	}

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

#include <windows.h>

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
