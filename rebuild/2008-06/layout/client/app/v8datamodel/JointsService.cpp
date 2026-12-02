// =============================================================================
// JointsService.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/JointsService.cpp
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

// 2008-06 native RBX::JointsService (inactive); evidence in native-headers/v8datamodel/JointsService.h.
// Verified by tests/record_native_services.py.
#include "v8datamodel/JointsService.h"
#include "v8datamodel/Workspace.h"
#include "v8tree/Service.h"
#include <boost/thread/once.hpp>

namespace RBX
{
	// 005e5500: no assertion code in 2008; the owner is cast back to its JointInstance and unparented.
	void JointsService::onEvent(const World* source, AutoDestroy event)
	{
		IJointOwner* jointOwner = event.joint->getJointOwner();

		if (jointOwner)
			static_cast<JointInstance*>(jointOwner)->setParent(NULL);
	}

	// 005e5860: jump table on getJointType() (vtable +0x14); ANCHOR_JOINT and others fall through. The joint is read
	// once into a local (esi holds it across all six create calls; this is spilled instead).
	void JointsService::onEvent(const World* source, AutoJoin event)
	{
		Joint* joint = event.joint;
		boost::shared_ptr<JointInstance> ji;

		switch (joint->getJointType())
		{
		case Joint::SNAP_JOINT:
			ji = Creatable<Instance>::create<Snap>(joint);
			break;
		case Joint::WELD_JOINT:
			ji = Creatable<Instance>::create<Weld>(joint);
			break;
		case Joint::GLUE_JOINT:
			ji = Creatable<Instance>::create<Glue>(joint);
			break;
		case Joint::ROTATE_JOINT:
			ji = Creatable<Instance>::create<Rotate>(joint);
			break;
		case Joint::ROTATE_P_JOINT:
			ji = Creatable<Instance>::create<RotateP>(joint);
			break;
		case Joint::ROTATE_V_JOINT:
			ji = Creatable<Instance>::create<RotateV>(joint);
			break;
		}

		ji->setParent(this);
	}

	// 005e5b50: the util/Events.h Notifier<World, E>::disconnect / connect helpers (each tests world +0x150 itself and
	// takes the null-checked Listener upcast of this), the same shape as the exact sibling PhysicsService::
	// onServiceProvider 005e8ec0. Rejected: one if (world) block around both calls per phase (156 bytes, world+0x20
	// null-check arm); a separate if (world) per call with dynamic_cast<Listener*>(this) (140 bytes, no this null
	// check before the first world test).
	void JointsService::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		Notifier<World, AutoJoin>::disconnect(world, this);
		Notifier<World, AutoDestroy>::disconnect(world, this);
		world = NULL;
		if (newProvider)
		{
			Workspace* workspace = ServiceProvider::create<Workspace>(newProvider);
			if (workspace)
				world = workspace->getWorld();
		}
		Notifier<World, AutoJoin>::connect(world, this);
		Notifier<World, AutoDestroy>::connect(world, this);
	}

	void JointsService::onDescendentAdded(Instance* instance)
	{
		Instance::onDescendentAdded(instance);

		IRenderable* renderable = dynamic_cast<IRenderable*>(instance);
		if (renderable)
			onAdded(renderable);
	}

	void JointsService::onDescendentRemoving(const boost::shared_ptr<Instance>& instance)
	{
		IRenderable* renderable = dynamic_cast<IRenderable*>(instance.get());
		if (renderable)
			onRemoving(renderable);

		Instance::onDescendentRemoving(instance);
	}

	// ServiceProvider find (unsplit; uses explicit name since JointsService is NonFactoryProduct<Instance,NULL>)
	template<class Class> size_t ServiceProvider::doGetClassIndex() {
		static size_t index = newIndex();
		return index;
	}
	template<class Class> void ServiceProvider::callDoGetClassIndex() { doGetClassIndex<Class>(); }
	template<class Class> size_t ServiceProvider::getClassIndex() {
		static boost::once_flag flag = BOOST_ONCE_INIT;
		boost::call_once(&callDoGetClassIndex<Class>, flag);
		return doGetClassIndex<Class>();
	}
	template<> JointsService* ServiceProvider::find<JointsService>() const {
		size_t index = getClassIndex<JointsService>();
		if (index + 1 > serviceArray.size()) {
			serviceArray.resize(index + 1, boost::shared_ptr<Instance>());
		} else {
			JointsService* service = static_cast<JointsService*>(serviceArray[index].get());
			if (service) return service;
		}
		boost::shared_ptr<Instance> item = findServiceByClassName(Name::declare("JointsService", -1));
		if (!item) return NULL;
		serviceArray[index] = item;
		return static_cast<JointsService*>(item.get());
	}
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::shared_ptr<RBX::JointInstance>;

// INFERRED: sub_004ac550 (placeholder name for 004ac550 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include <boost/shared_ptr.hpp>
#include "util/Name.h"
#include "v8tree/Instance.h"

namespace RBX {

typedef bool (Instance::*InstanceBoolSharedFn)(boost::shared_ptr<Instance>);

bool __fastcall sub_004ac550(const InstanceBoolSharedFn* self, int /*edx*/, Instance* p, boost::shared_ptr<Instance> a)
{
    return (p->*(*self))(a);
}

}

// from server: 100% by king_originala
extern "C" long __cdecl _InterlockedExchangeAdd(volatile long*, long);
#pragma intrinsic(_InterlockedExchangeAdd)

__forceinline void addReference(volatile long *count)
{
    _InterlockedExchangeAdd(count, 1);
}

struct Control {
    void *vtable;
    volatile long references;
};

struct Shared {
    void *object;
    Control *control;

    Shared(const Shared &);
    ~Shared();
};

__forceinline Shared::Shared(const Shared &other)
    : object(other.object), control(other.control)
{
    if (control)
        addReference(&control->references);
}

struct InsertResult {
    void *node;
    void *container;
    bool inserted;
};

struct Tree {
    InsertResult insert(void *const &);
};

struct Owner {
    char padding[0x2c90];
    Tree tree;
};

struct Base {
    Owner *owner;

    Base(Owner *);
};

__forceinline Base::Base(Owner *value)
    : owner(value)
{
}

struct S : Base {
    Shared shared;

    virtual ~S();
    S(Owner *, const Shared &);
};

S::S(Owner *value, const Shared &source)
    : Base(value), shared(source)
{
    void *object = source.object;
    value->tree.insert(object);
}
