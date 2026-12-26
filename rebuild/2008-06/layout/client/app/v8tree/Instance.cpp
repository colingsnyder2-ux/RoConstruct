// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8tree/PropertyChanged.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/Workspace.h"
#include "AppUnit558_2008/InstanceDescendantRemoving2008.h"
#include "v8tree/Instance.h"
#include "v8xml/SerializerV2.h"
#include "v8datamodel/Seat.h"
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
#include "script/Script.h"
#include "v8datamodel/Camera.h"

#ifdef DEFINE_PENDING
#include "v8datamodel/MergeBinder2008.h" // IReferenceBinder (announceID slot 0)
#endif
#include "util/Object.inl"
#include "v8tree/Service.inl"
#include "reflection/signal.inl"
#include "v8datamodel/GlobalSettings.inl"
#include "AppLeaves2008/DHTMLWindowService2008.h"

namespace RBX
{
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

	boost::shared_ptr<Instance> Instance::findFirstChildByName2(std::string findName, bool recursive)
	{
		return shared_from(recursive ? findFirstChildByNameRecursive(findName) : findFirstChildByName(findName));
	}
#endif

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

}

struct NativeSeatLayout
{
	static size_t partSize() { return sizeof(RBX::PartInstance); }
};

size_t nativeSeatInstanceSize()
{
	return sizeof(RBX::Instance);
}

size_t nativeSeatPartInstanceSize()
{
	return NativeSeatLayout::partSize();
}

size_t nativeSeatSize()
{
	return sizeof(RBX::Seat);
}

namespace RBX
{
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

BOOL CRobloxApp::openFiles(std::vector<std::string>::iterator first, std::vector<std::string>::iterator last)
{
	return std::find_if(first, last, boost::bind(&CRobloxApp::openFileFailed, this, _1)) == last;
}

int CRobloxApp::openFileFailed(std::string file)
{
	return !openFile(file);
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

		template void RefPropDescriptor<Instance, Instance>::assignIDREF(DescribedBase*, const InstanceHandle&) const;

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
	template void ServiceProvider::callDoGetClassIndex<JointsService>(); // 004ac610
}

template RBX::Reflection::SignalDesc<RBX::Instance,
    void(boost::shared_ptr<RBX::Instance>, const RBX::Reflection::PropertyDescriptor*)>::SignalDesc(const char*,
    const char*, const char*);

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
		Flag flag = {false};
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
struct DescDummy
{
	void ctor(const char* name, const char* argName);
};

// INFERRED: global object at 0x973ca0
extern DescDummy g_00973ca0;

extern "C" void fn_007fcac0();

extern "C" void fn_007f2b70()
{
	g_00973ca0.ctor("DescendantRemoving", "descendant");
	atexit((int(__cdecl*)(void))0 == 0 ? (void(__cdecl*)(void))fn_007fcac0 : 0);
}

// Tail-call thunk: jmp 0x45b2b0
// INFERRED: callee signature unknown; cdecl, no args touched by this thunk.
extern "C" void fn_0045b2b0();

extern "C" void fn_0045b820()
{
	fn_0045b2b0();
}

// 007bca0b code-page helper (HttpRecovery_007bca0b.cpp) called with (0, 0x900). Names INFERRED from the body.
int __stdcall Fn007bca0bSetCodePage(int enabled, int codePage);                     // 007bca0b
unsigned char g_mfcCodePageResult = (unsigned char)Fn007bca0bSetCodePage(0, 0x900); // 0097f6f0

// INFERRED: 00587590 is a 5-byte jump to RBX::FactoryProduct<class RBX::ChangeHistoryService,class RBX::Instance,RBX::sChangeHistoryService>::~FactoryProduct<class RBX::ChangeHistoryService,class RBX::Instance,RBX::sChangeHistoryService>: the destructor of a derived class with nothing of its own to destroy; the class name is a placeholder.
struct __declspec(novtable) Thunk_00587590
    : RBX::FactoryProduct<class RBX::ChangeHistoryService, class RBX::Instance, RBX::sChangeHistoryService>
{
	~Thunk_00587590();
};

Thunk_00587590::~Thunk_00587590() {}

template std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<
    std::basic_string<char, struct std::char_traits<char>, class std::allocator<char> > >::GetSet>
RBX::Reflection::PropDescriptor<class RBX::Instance,
    class std::basic_string<char, struct std::char_traits<char>, class std::allocator<char> > >::
    getset<class std::basic_string<char, struct std::char_traits<char>, class std::allocator<char> > (
        __thiscall RBX::Instance::*)(void) const>(
        class std::basic_string<char, struct std::char_traits<char>, class std::allocator<char> > (
            __thiscall RBX::Instance::*)(void) const,
        int);

// INFERRED: 0x14-byte refcount-style control block; vtable at 0x819868, two counts at +4/+8, payload at +0xc.
struct CtrlBlock
{
	virtual ~CtrlBlock() {}

	int uses;
	int weak;
	void* ptr;
	int pad; // INFERRED: size 0x14 requires it
};

struct Holder
{
	CtrlBlock* block;
};

// INFERRED: unknown owner class, treated as a holder of one pointer
extern "C" Holder* __fastcall fn_0045b830(Holder* self, int unusedEdx, void* arg)
{
	self->block = 0;
	CtrlBlock* b = (CtrlBlock*)::operator new(0x14);
	if (b)
	{
		b->uses = 1;
		b->weak = 1;
		b->ptr = arg;
	}
	self->block = b;
	return self;
}

struct FakeBoundProp
{
	void* vtable; // 0x973d54
	char pad[0x14];
	void* heapMember; // 0x973d6c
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
	std::string Instance::getClassNameStr() const
	{
		return getClassName().toString();
	}

	// Verbatim from the authentic App/v8tree/Instance.cpp descriptor block (L22).
	static Reflection::PropDescriptor<Instance, std::string> prop_className(
	    "className", "Data", &Instance::getClassNameStr, NULL, Reflection::PropertyDescriptor::UI);
}

template class RBX::CopyOnWrite<
    std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > >;
template class RBX::Reflection::SignalDescImpl<1, void(boost::shared_ptr<RBX::Instance>)>;
template class RBX::Reflection::TSignalDesc<void(boost::shared_ptr<RBX::Instance>)>;
template class RBX::Reflection::SignalDescImpl<1, void(const RBX::Reflection::PropertyDescriptor*)>;
template class RBX::Reflection::TSignalDesc<void(const RBX::Reflection::PropertyDescriptor*)>;
template class boost::signal1<void, const RBX::Reflection::PropertyDescriptor*, boost::last_value<void>, int,
    std::less<int>, boost::function<void(const RBX::Reflection::PropertyDescriptor*), std::allocator<void> > >;
template class boost::function1<void, boost::shared_ptr<RBX::Instance>, std::allocator<void> >;
template class boost::shared_ptr<RBX::Instance>;
template class boost::shared_ptr<RBX::StandardOut>;
template class boost::shared_ptr<boost::signals::detail::basic_connection>;
template class boost::shared_ptr<boost::signals::detail::signal_base_impl>;
template class boost::shared_ptr<
    std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > >;
template class boost::shared_ptr<
    std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>;
template class boost::signal1<void, boost::shared_ptr<RBX::Instance>, boost::last_value<void>, int, std::less<int>,
    boost::function<void(boost::shared_ptr<RBX::Instance>), std::allocator<void> > >;
template class std::_Tree<std::_Tmap_traits<boost::signals::detail::stored_group,
    std::list<boost::signals::detail::connection_slot_pair,
        std::allocator<boost::signals::detail::connection_slot_pair> >,
    boost::function2<bool, boost::signals::detail::stored_group, boost::signals::detail::stored_group,
        std::allocator<boost::function_base> >,
    std::allocator<std::pair<boost::signals::detail::stored_group const,
        std::list<boost::signals::detail::connection_slot_pair,
            std::allocator<boost::signals::detail::connection_slot_pair> > > >,
    0> >;
template class std::_Vector_const_iterator<RBX::Reflection::PropertyDescriptor*,
    std::allocator<RBX::Reflection::PropertyDescriptor*> >;
template class std::_Vector_const_iterator<boost::shared_ptr<RBX::Instance>,
    std::allocator<boost::shared_ptr<RBX::Instance> > >;
template class std::list<boost::signals::detail::connection_slot_pair,
    std::allocator<boost::signals::detail::connection_slot_pair> >;
template class std::vector<RBX::Listener<RBX::Instance, RBX::AncestorChanged>*,
    std::allocator<RBX::Listener<RBX::Instance, RBX::AncestorChanged>*> >;
template class std::vector<RBX::Listener<RBX::Instance, RBX::DescendantAdded>*,
    std::allocator<RBX::Listener<RBX::Instance, RBX::DescendantAdded>*> >;
template class std::vector<RBX::Listener<RBX::Instance, RBX::DescendantRemoving>*,
    std::allocator<RBX::Listener<RBX::Instance, RBX::DescendantRemoving>*> >;
template class std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > >;
template class RBX::Reflection::SignalDescImpl<2,
    void(boost::shared_ptr<RBX::Instance>, RBX::Reflection::PropertyDescriptor const*)>;
template class boost::_bi::value<RBX::ChangeHistoryService*>;
template class boost::_mfi::mf1<void, RBX::ChangeHistoryService, boost::shared_ptr<RBX::Instance> >;
template class boost::_mfi::mf2<void, RBX::ChangeHistoryService, boost::shared_ptr<RBX::Instance>,
    RBX::Reflection::PropertyDescriptor const*>;
template class boost::function2<void, boost::shared_ptr<RBX::Instance>, RBX::Reflection::PropertyDescriptor const*,
    std::allocator<void> >;
template class boost::function<void(boost::shared_ptr<RBX::Instance>, RBX::Reflection::PropertyDescriptor const*),
    std::allocator<void> >;
template class boost::signal2<void, boost::shared_ptr<RBX::Instance>, RBX::Reflection::PropertyDescriptor const*,
    boost::last_value<void>, int, std::less<int>,
    boost::function<void(boost::shared_ptr<RBX::Instance>, RBX::Reflection::PropertyDescriptor const*),
        std::allocator<void> > >;
template class boost::scoped_ptr<std::map<RBX::Reflection::SignalDescriptor const*,
    boost::shared_ptr<RBX::Reflection::SignalInstance>, std::less<RBX::Reflection::SignalDescriptor const*>,
    std::allocator<std::pair<RBX::Reflection::SignalDescriptor const* const,
        boost::shared_ptr<RBX::Reflection::SignalInstance> > > > >;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Association<RBX::Instance>::Item*> >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<RBX::Listener<RBX::Instance, RBX::AncestorChanged>*> >;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Listener<RBX::Instance, RBX::ChildAdded>*> >;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Listener<RBX::Instance, RBX::ChildRemoved>*> >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<RBX::Listener<RBX::Instance, RBX::DescendantAdded>*> >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<RBX::Listener<RBX::Instance, RBX::DescendantRemoving>*> >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<RBX::Listener<RBX::Instance, RBX::PropertyChanged>*> >;
template class std::_Container_base_aux_alloc_real<std::allocator<
    std::pair<RBX::Reflection::SignalDescriptor const* const, boost::shared_ptr<RBX::Reflection::SignalInstance> > > >;
template class std::_Tmap_traits<RBX::Reflection::SignalDescriptor const*,
    boost::shared_ptr<RBX::Reflection::SignalInstance>, std::less<RBX::Reflection::SignalDescriptor const*>,
    std::allocator<std::pair<RBX::Reflection::SignalDescriptor const* const,
        boost::shared_ptr<RBX::Reflection::SignalInstance> > >,
    0>;
template class std::_Tree<std::_Tmap_traits<RBX::Reflection::SignalDescriptor const*,
    boost::shared_ptr<RBX::Reflection::SignalInstance>, std::less<RBX::Reflection::SignalDescriptor const*>,
    std::allocator<std::pair<RBX::Reflection::SignalDescriptor const* const,
        boost::shared_ptr<RBX::Reflection::SignalInstance> > >,
    0> >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Reflection::SignalDescriptor const*,
    boost::shared_ptr<RBX::Reflection::SignalInstance>, std::less<RBX::Reflection::SignalDescriptor const*>,
    std::allocator<std::pair<RBX::Reflection::SignalDescriptor const* const,
        boost::shared_ptr<RBX::Reflection::SignalInstance> > >,
    0> >::_Node*>;
template class std::map<RBX::Reflection::SignalDescriptor const*, boost::shared_ptr<RBX::Reflection::SignalInstance>,
    std::less<RBX::Reflection::SignalDescriptor const*>,
    std::allocator<std::pair<RBX::Reflection::SignalDescriptor const* const,
        boost::shared_ptr<RBX::Reflection::SignalInstance> > > >;
template RBX::DebugSettings& RBX::GlobalSettingsItem<RBX::DebugSettings, RBX::sDebugSettings>::singleton();
template std::map<const RBX::Name*, const RBX::ICreator*>& RBX::AbstractFactoryProduct<RBX::Instance>::getCreators();
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<AuthoringSettings, RBX::GlobalSettings::Item,
    sAuthoringSettings>::Creator::create() const;
template void RBX::Name::callDoDeclare<RBX::HUMAN::sDead>();
template RBX::Association<RBX::Instance>::~Association();
template RBX::Reflection::Described<RBX::Instance, RBX::sInstance, RBX::Reflection::DescribedBase>::Described();
template void RBX::Name::callDoDeclare<RBX::Reflection::Metadata::sEvents>();
template void RBX::Name::callDoDeclare<RBX::sCamera>();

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
}

namespace RBX
{
	inline CanAggregateChanged::CanAggregateChanged(const CanAggregateChanged& other) : canClump(other.canClump) {}

	template void Notifier<Instance, PropertyChanged>::raise(
	    PropertyChanged, Listener<Instance, PropertyChanged>*) const;
	template void Notifier<Instance, PropertyChanged>::raise(PropertyChanged) const throw();
	template void Notifier<PartInstance, CanAggregateChanged>::raise(CanAggregateChanged) const throw();
	template void Notifier<Selection, SelectionChanged>::raise(
	    SelectionChanged, Listener<Selection, SelectionChanged>*) const;
}

template void RBX::Notifier<RBX::World, RBX::AutoJoin>::raise(
    RBX::AutoJoin, RBX::Listener<RBX::World, RBX::AutoJoin>*) const;

template void RBX::Notifier<RBX::RunService, RBX::RunState>::raise(
    RBX::RunState, RBX::Listener<RBX::RunService, RBX::RunState>*) const;

template void RBX::Notifier<RBX::Workspace, RBX::DrawChanged>::raise(
    RBX::DrawChanged, RBX::Listener<RBX::Workspace, RBX::DrawChanged>*) const;

template void RBX::Notifier<RBX::Instance, RBX::AncestorChanged>::raise(
    RBX::AncestorChanged, RBX::Listener<RBX::Instance, RBX::AncestorChanged>*) const;

template void RBX::Notifier<RBX::RunService, RBX::RunTransition>::raise(
    RBX::RunTransition, RBX::Listener<RBX::RunService, RBX::RunTransition>*) const;

template void RBX::Notifier<RBX::Instance, RBX::DescendantAdded>::raise(
    RBX::DescendantAdded, RBX::Listener<RBX::Instance, RBX::DescendantAdded>*) const;

#pragma float_control(precise, on, push)
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

namespace RBX
{
	class Instance;

	struct Local_RefIO_Handle
	{
		char d[8];
		Local_RefIO_Handle(Instance* i);
	};

	Local_RefIO_Handle::Local_RefIO_Handle(Instance* i)
	{
		new (this) InstanceHandle(i);
	}
}
#pragma float_control(pop)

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
