// 2008-06 native RBX::Instance::clone 00559350 and setParent 0055a8f0 drafts (inactive), rows of the v8tree/Instance.cpp
// unit (AppUnit558_2008Instance.cpp holds the rest; flags are that unit's defaults). Batch 32 replaced the former body
// of this file: it included work/native-client/lane-drafts/class_RBX_Instance/v8tree/Instance.h, which no longer
// exists (every prove compiled nothing), and spelled 00559350 as a placeholder `sub_00559350` returning a 28-byte
// struct. 00559350 is ?clone@Instance@RBX@@QAE?AV?$shared_ptr@VInstance@RBX@@@boost@@XZ (registry; callers
// Flag::doUglyPeriodicCloneHack 00618f70 and the PlayerCharacter backpack copy): SerializerV2::newRootElement 00591a30,
// write() (vtable +0x38), the inline XmlElement::addChild (Parent list first +4 / last +8), func_00559250 =
// Instance::fromXmlRoot (static; ArchiveBinder 00593480 + SerializerV2::loadInstances 00593250 into a vector, front or
// empty; openrbx v8tree/Instance.cpp fromXmlRoot), then `delete root` (~XmlElement 00413a70, operator delete).
//
// Both bodies are guarded. clone needs `static boost::shared_ptr<Instance> fromXmlRoot(::XmlElement*); // 00559250` in
// the core v8tree/Instance.h (proposal). Measured batch 32 against a scratch copy of that header with the declaration:
// 00559350 IDENTICAL (relocs masked, 149 B).
#include "v8tree/Instance.h"
#include "v8xml/SerializerV2.h"
#include <boost/scoped_ptr.hpp>

#ifdef NATIVE_INSTANCE_FROMXMLROOT_DECLARED
namespace RBX {
// INFERRED: the donor's inline Instance::toNewXmlRoot(Instance*) (openrbx v8tree/Instance.cpp), file-local because the
// core header does not declare it; it is inlined into clone in the target.
static inline XmlElement* toNewXmlRoot(Instance* instance)
{
    XmlElement* root = SerializerV2::newRootElement();
    root->addChild(instance->write());
    return root;
}

// 00559350
boost::shared_ptr<Instance> Instance::clone()
{
    boost::scoped_ptr<XmlElement> root(toNewXmlRoot(this));
    return fromXmlRoot(root.get());
}
}
#endif

// 0055a8f0 setParent: the earlier draft, kept guarded. It needs declarations the core v8tree/Instance.h lacks
// (isAncestorOf 004c9c50, signalDescendentAdded 00558220, signalDescendentRemoving 00558370, an out-of-line
// shared_from) and the ChildAdded / ChildRemoved payload definitions; see the batch 31 Instance.h proposal.
#ifdef NATIVE_INSTANCE_SETPARENT_DECLARED
#include <G3D/format.h>
#include <stdexcept>
#include <algorithm>

namespace RBX {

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

namespace RBX {
bool Instance::canAddChild(const Instance* child) const
{
    if (child->contains(this)) return false;
    if (child->parent == this) return false;
    if (askAddChild(child)) return true;
    if (child->askSetParent(this)) return true;
    return false;
}

// 0041f390: canAddChild 0041f340 stays an out-of-line call in the original.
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
// Original 00458e90 returns without modifying either service provider.
#ifndef NATIVE_INSTANCE_EXTERNAL_BASE_CALLBACKS
void RBX::Instance::onServiceProvider(const ServiceProvider*, const ServiceProvider*) {}
#endif

void RBX::Instance::onChildChanged(Instance* instance, const PropertyChanged& event)
{
    Instance* p = parent;
    if (p) p->onChildChanged(instance, event);
}

#include "v8xml/XmlElement.h"

namespace RBX {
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

// 00558110: serialize each child that returns an XML element.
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

// Layout probe for the inactive native Seat header; tests/record_native_seat.py checks each function body is
// `mov eax, imm32; ret` with the value from the binary:
//   sizeof(Instance)  0x130  (Instance constructor 0055b7e0; Seat's Instance-range adjustor thunks 0063d560..0063d630)
// Seat (0x43c, fields +0x3e8..+0x420) is not asserted: the current native PartInstance.h does not have the 2008
// non-virtual size 0x3e8, so its asserts stay behind NATIVE_SEAT_LAYOUT until it does.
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

// Ownerless candidate: func_007f1c20
// 42 bytes, symbol: func_007f1c20
// Lease: ownerless:007f1c20 (RBX::unknown, colin, expires ~2026-11-19 08:45)
// Status: investigated but not matched - shape similar to already-proved function but no byte-exact proof
//
// Assembly:
//   push 0x82329c
//   push 0x823294
//   push 0x823258
//   push 0x823280
//   mov ecx, 0x970bb4
//   call 0x4a0150  ; fn_004a0150 [unit? RBX::Network::VClient::?$FactoryProduct]
//   push 0x7fbb20  ; fn_007fbb20 [unit? seg_007f0000]
//   call 0x6a17af  ; fn_006a17af [unit? ActiveDocView]
//   pop ecx
//   ret
//
// Mined analog (STATEMENT ORDER ONLY, NEVER COPY ITS STRUCTS):
//   extern int g_007f1c20_0;
//   extern int g_007f1c20_1;
//   extern int g_007f1c20_2;
//   extern int g_007f1c20_3;
//   roc-flags: /O2 /GS- /EHsc /MD /Ob2 /Oy /GF
//   struct O_007f1c20 { int m(void*, void*, void*, void*); };
//   extern O_007f1c20 g_obj_007f1c20;
//   extern int g_tail_007f1c20;
//   void func_007f1c20()
//   {
//       g_obj_007f1c20.m((void*)&g_007f1c20_0, (void*)&g_007f1c20_1, (void*)&g_007f1c20_2, (void*)&g_007f1c20_3);
//       tail_fn_007f1c20(&g_tail_007f1c20);
//   }
//
// Investigation status:
//   - No RTTI descriptors referenced
//   - No recorded failures in the matching system
//   - 79% assembly diff match with 007f8be0 (already proved by colin, 100% match)
//     The proved function 007f8be0 has struct O_007f8be0 { int m(void*, void*, int, int); }
//     with method taking 2 ints instead of 2 void*s - types differ
//   - 3 nearest byte-exact matched functions (sim=0.86, size=37):
//       * 007f7e60: AppUnit628Explosion.cpp - RBX::Explosion unit (inactive)
//       * 007f3440: ChangeHistoryStart.cpp - FactoryProduct/SignalDescImpl (inactive)
//       * 007f2800: App__util__RunStateOwner__O2Ob2OyGFGSE.cpp - donor unit (inactive)
//   - Calls RBX::Network::VClient::?$FactoryProduct and ActiveDocView unit function
//   - Shares assembly shape with already-proved 007f8be0 but with type differences
//
// Conclusion:
//   This function has a similar assembly shape to an already-proved function
//   (007f8be0), but the types in the mined analog differ (void* vs int parameter types)
//   so no byte-exact proof can be claimed. The nearest candidates are all marked
//   inactive. Case parked with evidence. Do not invent class/fields/ABI.
//
// Lease: ownerless:007f1c20 -- RBX::unknown -- expires when lease released.

namespace RBX {
// 007f2b10 / 007f2b30: the original constructs these two before ancestryChanged (007f2b90)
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
// 007f2bb0: strings 0082da38 "Changed", 0080f0f4 "property"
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
    connectionRemoved = Instance::event_descendentRemoving.connect(context, boost::bind(&ChangeHistoryService::onHistoryRemoving, this, _1), 10);
    connectionChanged = Instance::event_itemChanged.connect(context, boost::bind(&ChangeHistoryService::onHistoryChanged, this, _1, _2), 10);
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class RBX::Reflection::SignalDescImpl<2,void __cdecl(boost::shared_ptr<RBX::Instance>,RBX::Reflection::PropertyDescriptor const *)>;
template class boost::_bi::value<RBX::ChangeHistoryService *>;
template class boost::_mfi::mf1<void,RBX::ChangeHistoryService,boost::shared_ptr<RBX::Instance> >;
template class boost::_mfi::mf2<void,RBX::ChangeHistoryService,boost::shared_ptr<RBX::Instance>,RBX::Reflection::PropertyDescriptor const *>;
template class boost::function2<void,boost::shared_ptr<RBX::Instance>,RBX::Reflection::PropertyDescriptor const *,std::allocator<void> >;
template class boost::function<void __cdecl(boost::shared_ptr<RBX::Instance>,RBX::Reflection::PropertyDescriptor const *),std::allocator<void> >;
template class boost::signal2<void,boost::shared_ptr<RBX::Instance>,RBX::Reflection::PropertyDescriptor const *,boost::last_value<void>,int,std::less<int>,boost::function<void __cdecl(boost::shared_ptr<RBX::Instance>,RBX::Reflection::PropertyDescriptor const *),std::allocator<void> > >;

namespace RBX {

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

namespace RBX {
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

namespace RBX {
Reflection::BoundProp<bool, 1> Instance::propArchivable("archivable", "Behavior", &Instance::archivable, Reflection::PropertyDescriptor::STANDARD);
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

namespace RBX {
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

// Inactive candidate: listener and signal ABI still under investigation.

namespace RBX {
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

namespace RBX {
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

namespace RBX {
std::string Instance::getFullName() const {
    if (parent) {
        if (parent->parent)
            return parent->getFullName() + "." + name;
        return name;
    }
    return "";
}
}

// Inactive candidate: lifetime bodies match; dependent ABI and linkage remain open.
#include <windows.h>

namespace RBX {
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

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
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

namespace RBX {
const Reflection::PropDescriptor<Instance, std::string> Instance::desc_Name("Name", "Data", &Instance::getName, &Instance::setName, Reflection::PropertyDescriptor::STANDARD);
}

namespace RBX {
const Reflection::RefPropDescriptor<Instance, Instance> Instance::propParent("Parent", "Data", &Instance::getParent, &Instance::setParent, Reflection::PropertyDescriptor::UI);
}

namespace RBX {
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

#include "CRobloxApp.h"

BOOL CRobloxApp::openFiles(std::vector<std::string>::iterator first,
                          std::vector<std::string>::iterator last)
{
    return std::find_if(first, last, boost::bind(&CRobloxApp::openFileFailed, this, _1)) == last;
}

int CRobloxApp::openFileFailed(std::string file)
{
    return !openFile(file);
}

// 2008-06 native rows of the application range 00404000..00408000 (inactive): Roblox template instances that the
// ATL COM unit of CApp (00405da0..0040995f) emits. Verified by tests/record_native_app_unit404.py (document-swap
// flags, VS2008 RTM 21022). Only committed native headers are included, read-only; no declaration is added.
#include "v8datamodel/DebugSettings.h"
#include "util/Object.h"

namespace RBX
{
	// 00407be0: GlobalSettingsItem<DebugSettings>::singleton. Same body as the GameSettings instance 0044bee0
	// (native-classes/GameSettings.cpp): lock GlobalSettings::mutex (do_lock 00563090 / do_unlock 005630e0 on
	// 00974aa0), test sing (0096c318), create the item through Creatable<Instance>::create<DebugSettings> (00407820)
	// and parent it to GlobalSettings::singleton() (005690f0) with setParent (0055a8f0).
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

template RBX::DebugSettings& RBX::GlobalSettingsItem<RBX::DebugSettings, RBX::sDebugSettings>::singleton();

// 00405da0: AbstractFactoryProduct<Instance>::getCreators (util/Object.h inline body; the function-local map
// 0096c2b4 with guard bit 0096c2d4, the _Tree constructor 00446110 and the atexit 006a17af of its destructor 007fa0a0).
template std::map<const RBX::Name*, const RBX::ICreator*>& RBX::AbstractFactoryProduct<RBX::Instance>::getCreators();

#include "ErrorUploaderState.h"

// Constructor 0044d0c0; allocation 0x48 in ErrorUploader's constructor.

ErrorUploader::data::data()
{
}

#include "util/GuidRegistry.h"
#include <boost/thread/once.hpp>

namespace RBX {

GuidRegistry* guidRegistry = 0;
boost::once_flag guidRegistryInitialized = BOOST_ONCE_INIT;

void initializeGuidRegistry()
{
    guidRegistry = new GuidRegistry;
}
}

// INFERRED: sub_0057d540 (placeholder name for 0057d540 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/Name.h"
#include "V8DataModel/PVInstance.h"

namespace RBX {

void sub_0057d540(Controller::ControllerType type, PVInstance* pv)
{
	pv->setControllerType(type);
}

}


// 2008-06 native RBX::Instance::findChildIndex 00558ac0 (inactive). Called on the parent by LocalBackpackItem::render2d
// 005fb900 and BackpackItem render 005d05d0: the index of `child` in the children vector (+0x108), found by comparing
// shared_ptr<Instance> (the child's shared_from_this, enable_shared_from_this base +0xe4).

namespace RBX
{
	int Instance::findChildIndex(const Instance* child) const
	{
		const std::vector<boost::shared_ptr<Instance> >& all = *children;
		std::vector<boost::shared_ptr<Instance> >::const_iterator it = std::find(all.begin(), all.end(), const_cast<Instance*>(child)->shared_from_this());
		return it - all.begin();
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

// 2008-06 native RefPropDescriptor<Class, ReturnType>::assignIDREF (inactive). reflection/reflection.h declares the
// IIDREF override without a body. The override is introduced by the non-primary base IIDREF, so MSVC passes the IIDREF
// subobject as this: getset is the word right after the IIDREF vftable (+4). The body copies the handle's target
// (InstanceHandle::getTarget, called out of line at 004915b0, identical-code folded with slot_base::get_data), then
// stores target.get() through the GetSet vftable slot 3 (+0xc, setValue(DescribedBase*, ReturnType* const&)) and
// releases the shared_ptr copy (ret 8).
#include "reflection/reflection.h"
#include "util/Handle.h"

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

		// 00585380 ?assignIDREF@?$RefPropDescriptor@VInstance@RBX@@V12@@Reflection@RBX@@UBEXPAVDescribedBase@23@ABVInstanceHandle@3@@Z
		template void RefPropDescriptor<Instance, Instance>::assignIDREF(DescribedBase*, const InstanceHandle&) const;
	}
}

// 2008-06 native RefPropDescriptor<Class, ReturnType>::getRefValue instance (inactive). reflection/reflection.h declares
// getValue and getRefValue without a body; flags line copied from the sibling RefPropDescriptorTemplates2008.cpp
// (setRefValue instances). getValue is the getset vtable slot 2 (+8) call, inlined; the ReturnType* result converts
// to DescribedBase* (+0x14 inside Instance, NULL-preserving).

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

		// 00585360 ?getRefValue@?$RefPropDescriptor@VInstance@RBX@@V12@@Reflection@RBX@@UBEPAVDescribedBase@23@PBV423@@Z
		// (registry identity-closure; the same 30-byte body fills slot getRefValue of many RefPropDescriptor vtables,
		// 00821b84, 008228bc, 0082d798, ..., identical-code folded).
		template DescribedBase* RefPropDescriptor<Instance, Instance>::getRefValue(const DescribedBase*) const;
	}
}

#include "SelectionGroup.h"

namespace RBX {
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

// 2008-06 native ServiceProvider service-template rows of the COMDAT run 004b3060..004b3d70 (inactive):
//   * create<Teams>() const 004b3b40 (228 B): ??$create@VTeams@RBX@@@ServiceProvider@RBX@@QBEPAVTeams@1@XZ (registry).
//     find<Teams>() const 0049a580, else Creatable<Instance>::create<Teams>() 00490450, getClassIndex (call_once
//     00557330 on callDoGetClassIndex<Teams> 004969f0, doGetClassIndex 004962f0), the checked serviceArray store
//     (shared_ptr assign 004025b0), setParent(this) 0055a8f0, shared_ptr<Teams> release inline. Same generic create<C>()
//     shape as create<TimerService> 00492020 (AppUnit48C_2008Services.cpp) and create<ContentProvider> 0041eea0.
//   * callDoGetClassIndex<JointsService>() 004ac610 (5 B tail jump to doGetClassIndex 004ab4d0; passed to call_once by
//     find<JointsService> 004b34c0).
// v8tree/Service.h declares these templates without bodies; the definitions are the ones AppUnit48C_2008Services.cpp
// uses. find<JointsService> 004b34c0 itself is defined (near miss) in JointsService.cpp: not duplicated here.
#include "v8tree/Service.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/JointsService.h"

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

	// 004b3b40 (228 B).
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

// 2008-06 subchat_2 recoveries (inactive). 00578790: Instance "ChildAdded"-style signal ctor.
#include "reflection/signal.h"

template RBX::Reflection::SignalDesc<RBX::Instance, void(boost::shared_ptr<RBX::Instance>, const RBX::Reflection::PropertyDescriptor*)>::SignalDesc(const char*, const char*, const char*);

// 0040d8a0 ?create@Creator@?$FactoryProduct@VAuthoringSettings@@VItem@GlobalSettings@RBX@@$1?sAuthoringSettings@@3PADA@RBX@@UBE?AV?: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "AuthoringSettings.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<AuthoringSettings, RBX::GlobalSettings::Item, sAuthoringSettings>::Creator::create() const;
