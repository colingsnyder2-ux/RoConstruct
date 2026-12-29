// ClumpStage.cpp
// Clump/assembly/tree stages, reflection object descriptors, Lua ThreadRef, and InterpolatingPhysicsReceiver.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma float_control(precise, off, push)
#include "../../libraries/raknet30-2008/Source/BitStream.h"
#include "Network/PhysicsSenders.h"
#include "Network/NetworkSettings.h"
#include "util/Streaming.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/ModelInstance.h"
#include "Network/Replicator.h"
#include "Network/Player.h"
#include "v8world/Assembly.h"
#include "v8datamodel/Backpack.h"
#include "v8tree/InstanceAncestry.h"
#include "v8world/ClumpStage.h"
#include "v8world/Joint.h"
#include "v8world/Primitive.h"
#include "v8world/SleepStage.h"
#include "v8world/CleanStage.h"
#include "v8world/JointStage.h"
#include "v8world/AssemblyStage.h"
#include "v8world/SimJobStage.h"
#include "v8kernel/Kernel.h"
#include "reflection/Metadata.h"
#include "v8datamodel/DebugSettings.h"
#include "v8datamodel/Feature.h"
#include "v8datamodel/SpecialShape.h"
#include "script/ScriptContext.h"
#include "v8tree/ServiceFind.h"
#include "util/Log.h"
#include <boost/pool/singleton_pool.hpp>

namespace RBX
{
	Joint* getJoint(Primitive* p, Joint::JointType jointType);

	IStage::StageType ClumpStage::getStageType()
	{
		return CLUMP_STAGE;
	}

	// Removes the primitive along with its free or anchor joint.
	void ClumpStage::onPrimitiveRemoving(Primitive* p)
	{
		Joint* j = p->getFirstJoint();
		static_cast<IWorldStage*>(getDownstream())->onEdgeRemoving(j);
		static_cast<TreeStage*>(getDownstream())->onPrimitiveRemoving(p);
		j->removeFromPipeline(this);
		delete j;
		p->removeFromStage(this);
	}

	// Adds the primitive with an anchor joint if anchored, else a free joint.
	void ClumpStage::onPrimitiveAdded(Primitive* p)
	{
		p->putInStage(this);
		static_cast<TreeStage*>(getDownstream())->onPrimitiveAdded(p);

		Joint* joint;

		if (p->getAnchor())
			joint = new AnchorJoint(p);
		else
			joint = new FreeJoint(p);

		joint->putInStage(this);
		static_cast<IWorldStage*>(getDownstream())->onEdgeAdded(joint);
	}

	void ClumpStage::stepUi(int uiStepId)
	{
		for (std::set<Edge*>::iterator it = set10.begin(); it != set10.end(); ++it)
			static_cast<Joint*>(*it)->stepUi(uiStepId);
	}

	// Swaps the free joint for an anchor joint.
	void ClumpStage::onPrimitiveAddedAnchor(Primitive* p)
	{
		Joint* freeJoint = getJoint(p, Joint::FREE_JOINT);
		Joint* anchorJoint = new AnchorJoint(p);
		anchorJoint->putInStage(this);
		static_cast<IWorldStage*>(getDownstream())->onEdgeAdded(anchorJoint);
		onEdgeRemoving(freeJoint);
	}

	// Swaps the anchor joint for a free joint.
	void ClumpStage::onPrimitiveRemovedAnchor(Primitive* p)
	{
		Joint* anchorJoint = getJoint(p, Joint::ANCHOR_JOINT);
		Joint* freeJoint = new FreeJoint(p);
		freeJoint->putInStage(this);
		static_cast<IWorldStage*>(getDownstream())->onEdgeAdded(freeJoint);
		onEdgeRemoving(anchorJoint);
	}

	ClumpStage::ClumpStage(IStage* upstream, World* world) : IWorldStage(upstream, new TreeStage(this, world), world) {}

	ClumpStage::~ClumpStage() {}

	void ClumpStage::process()
	{
		static_cast<TreeStage*>(getDownstream())->process();
	}

	// Wakes the assembly if the change altered whether it can sleep.
	void ClumpStage::onPrimitiveCanSleepChanged(Primitive* p)
	{
		static_cast<TreeStage*>(getDownstream())->process();

		Assembly* assembly = p->getAssemblyNoCheck();
		bool before = assembly->getCanSleep();
		assembly->onPrimitiveCanSleepChanged(p);

		if (before != assembly->getCanSleep())
			static_cast<SleepStage*>(findStage(IStage::SLEEP_STAGE))->onWakeUpRequest(assembly, false);
	}

	// Tracks a new joint that needs stepping on UI frames.
	void ClumpStage::onEdgeAdded(Edge* e)
	{
		IWorldStage::onEdgeAdded(e);
		if (e->getEdgeType() == Edge::JOINT)
		{
			Joint* joint = static_cast<Joint*>(e);
			Edge* entry = e;
			if (joint->canStepUi())
				set10.insert(entry);
		}
	}

	// Stops tracking a removed joint that needed UI stepping.
	void ClumpStage::onEdgeRemoving(Edge* e)
	{
		if (e->getEdgeType() == Edge::JOINT)
		{
			Joint* joint = static_cast<Joint*>(e);
			Edge* entry = e;
			if (joint->canStepUi())
				set10.erase(entry);
		}
		IWorldStage::onEdgeRemoving(e);
	}

	CleanStage::CleanStage(IStage* upstream, World* world) : IWorldStage(upstream, new JointStage(this, world), world)
	{
	}

	IStage::StageType CleanStage::getStageType()
	{
		return CLEAN_STAGE;
	}

	void CleanStage::onPrimitiveAdded(Primitive* p)
	{
		p->putInStage(this);
		getJointStage()->onPrimitiveAdded(p);
	}

	void CleanStage::onPrimitiveRemoving(Primitive* p)
	{
		getJointStage()->onPrimitiveRemoving(p);
		p->removeFromPipeline(this);
	}

	void CleanStage::onJointPrimitiveNulling(Joint* j, Primitive* nulling)
	{
		if (j->downstreamOfStage(this))
			getDownstreamWS()->onEdgeRemoving(j);
	}

	// Passes a joint downstream only while it connects two different primitives.
	void CleanStage::onJointPrimitiveSet(Joint* j, Primitive* p)
	{
		if (j->getPrimitive(0) && j->getPrimitive(1) && j->getPrimitive(0) != j->getPrimitive(1))
		{
			if (!j->downstreamOfStage(this))
				getDownstreamWS()->onEdgeAdded(j);
		}
		else
		{
			if (j->downstreamOfStage(this))
				getDownstreamWS()->onEdgeRemoving(j);
		}
	}

	// Removes an edge from downstream and from the pipeline.
	void CleanStage::onEdgeRemoving(Edge* e)
	{
		if (e->downstreamOfStage(this))
			getDownstreamWS()->onEdgeRemoving(e);
		e->removeFromPipeline(this);
	}

	// Accepts an edge and forwards it if it joins two different primitives.
	void CleanStage::onEdgeAdded(Edge* edge)
	{
		edge->putInStage(this);
		if (edge->getPrimitive(0) && edge->getPrimitive(1) && edge->getPrimitive(0) != edge->getPrimitive(1))
			static_cast<IWorldStage*>(getDownstream())->onEdgeAdded(edge);
	}

	IStage::StageType AssemblyStage::getStageType()
	{
		return ASSEMBLY_STAGE;
	}

	AssemblyStage::AssemblyStage(IStage* upstream, World* world)
	    : IWorldStage(upstream, new SleepStage(this, world), world)
	{
	}

	AssemblyStage::~AssemblyStage() {}

	// Steps the joints that need it, then the later stages.
	void AssemblyStage::stepWorld(int worldStepId, int uiStepId, bool throttling, bool moveBodiesTest)
	{
		for (std::set<Joint*>::iterator it = joints.begin(); it != joints.end(); ++it)
			(*it)->stepWorld();
		IStage::stepWorld(worldStepId, uiStepId, throttling, moveBodiesTest);
	}

	void AssemblyStage::wakeAssembly(Assembly* assembly)
	{
		static_cast<SleepStage*>(getDownstream())->onWakeUpRequest(assembly, false);
	}

	void AssemblyStage::onAssemblyAdded(Assembly* assembly)
	{
		assembly->putInStage(this);
		static_cast<SleepStage*>(getDownstream())->onAssemblyAdded(assembly);
	}

	void AssemblyStage::onAssemblyRemoving(Assembly* assembly)
	{
		static_cast<SleepStage*>(getDownstream())->onAssemblyRemoving(assembly);
		assembly->removeFromStage(this);
	}

	// Adds a joint or contact, hiding any contact that a joint now replaces.
	void AssemblyStage::onEdgeAdded(Edge* e)
	{
		// INFERRED: both assemblies' externalEdgesDirty (+0x14) is set before the edge enters the stage.
		Assembly* a0 = e->getPrimitive(0)->getAssemblyNoCheck();
		Assembly* a1 = e->getPrimitive(1)->getAssemblyNoCheck();
		a0->externalEdgesDirty = true;
		a1->externalEdgesDirty = true;

		e->putInStage(this);

		if (e->getEdgeType() == Edge::CONTACT)
		{
			Joint* j = Primitive::getJoint(e->getPrimitive(0), e->getPrimitive(1));
			if (!j || !j->downstreamOfStage(this))
				getDownstreamWS()->onEdgeAdded(e);
		}
		else
		{
			Contact* c = Primitive::getContact(e->getPrimitive(0), e->getPrimitive(1));
			if (c && c->downstreamOfStage(this))
				getDownstreamWS()->onEdgeRemoving(c);

			getDownstreamWS()->onEdgeAdded(e);

			Joint* j = static_cast<Joint*>(e);
			if (j->canStepWorld())
				joints.insert(j);
		}
	}

	// Removes a joint or contact and restores a contact hidden by the joint.
	void AssemblyStage::onEdgeRemoving(Edge* e)
	{
		Assembly* a0 = e->getPrimitive(0)->getAssemblyNoCheck();
		Assembly* a1 = e->getPrimitive(1)->getAssemblyNoCheck();
		a0->externalEdgesDirty = true;
		a1->externalEdgesDirty = true;

		if (e->downstreamOfStage(this))
			getDownstreamWS()->onEdgeRemoving(e);

		if (e->getEdgeType() != Edge::CONTACT)
		{
			Joint* j = static_cast<Joint*>(e);
			joints.erase(j);
			j->canStepWorld(); // INFERRED: slot 11 is called and its result unused

			Contact* c = Primitive::getContact(e->getPrimitive(0), e->getPrimitive(1));
			if (c && c->inStage(this))
				getDownstreamWS()->onEdgeAdded(c);
		}

		e->removeFromStage(this);
	}

	IStage::StageType SimJobStage::getStageType()
	{
		return SIMJOB_STAGE;
	}

	void SimJobStage::onEdgeAdded(Edge* e)
	{
		e->putInStage(this);
		e->putInKernel(getKernel());
	}

	void SimJobStage::onEdgeRemoving(Edge* e)
	{
		e->removeFromKernel();
		e->removeFromStage(this);
	}

	// Adds a job to the list and links it to its assembly.
	void SimJobStage::insertSimJob(SimJob* job)
	{
		if (job->getAssembly())
		{
			job->getAssembly()->setSimJob(job);
		}
		simJobs.push_back(job);
		job->stageIterator = --simJobs.end();
	}

	void SimJobStage::addSimJob(SimJob* job)
	{
		insertSimJob(job);
	}

	// Removes a job, moving its mechanisms to another job.
	void SimJobStage::eraseSimJob(SimJob* job)
	{
		SimJob* other = (simJobs.size() > 1) ? getNextSimJob(job) : NULL;
		SimJob::transferMechanisms(job, other);
		simJobs.erase(job->stageIterator);
		if (job->getAssembly())
		{
			job->getAssembly()->setSimJob(NULL);
		}
	}

	void SimJobStage::removeSimJob(SimJob* job)
	{
		eraseSimJob(job);
	}

	// Puts an assembly into the kernel and gives it a job.
	void SimJobStage::addAssembly(Assembly* a)
	{
		a->putInStage(this);
		a->putInKernel(getKernel());
		getKernel()->insertBody(a->getBody());
		insertSimJob(new AssemblySimJob(a));
	}

	// Deletes the assembly's job and removes it from the kernel.
	void SimJobStage::removeAssembly(Assembly* a)
	{
		SimJob* job = a->getSimJob();
		eraseSimJob(job);
		delete job;
		getKernel()->removeBody(a->getBody());
		a->removeFromKernel();
		a->removeFromStage(this);
	}

	// Notifies the job's assembly that it moved.
	static void notifyJobMovingPrimitives(SimJob* job)
	{
		if (job->getAssembly())
		{
			job->getAssembly()->notifyMoved();
		}
	}

	void SimJobStage::notifyMovingPrimitives()
	{
		std::for_each(simJobs.begin(), simJobs.end(), notifyJobMovingPrimitives);
	}

		SimJobStage::SimJobStage(IStage* upstream, World* world) : IWorldStage(upstream, new Kernel(this), world) {}

	IMovingManager::~IMovingManager() {}

	IMoving::IMoving() : iMovingManager(NULL), stepsToSleep(0) {}

	// makeMoving and moved have no out-of-line copy in the image; inlined into notifyMoved / setMovingManager.
	void IMovingManager::moved(IMoving* iMoving)
	{
		moving.insert(iMoving);
	}

	// Ends aggregation and tells the manager the object moved.
	void IMoving::makeMoving()
	{
		onCanAggregateChanged(false);
		if (iMovingManager)
			iMovingManager->moved(this);
	}

	// Wakes a sleeping object and adds it to the moving set.
	void IMoving::notifyMoved(void)
	{
		if (stepsToSleep == 0)
		{
			stepsToSleep = 30;
			onCanAggregateChanged(false);
			if (iMovingManager != 0)
			{
				iMovingManager->moving.insert(this);
			}
		}
	}

	IMovingManager::IMovingManager()
	{
		current = moving.end();
	}

	// Removes an object from the moving set while keeping the iterator valid.
	void IMovingManager::remove(IMoving* iMoving)
	{
		if (current != moving.end() && *current == iMoving)
			current = moving.erase(current);
		else
			moving.erase(iMoving);
	}

	// Counts down each moving object and removes those that reached sleep.
	void IMovingManager::onMovingHeartbeat()
	{
		current = moving.begin();
		while (current != moving.end())
		{
			IMoving* iMoving = *current;
			if (iMoving->stepsToSleep > 1)
			{
				iMoving->stepsToSleep--;
				++current;
			}
			else
			{
				iMoving->stepsToSleep = 0;
				iMoving->onCanAggregateChanged(true);
				remove(iMoving);
			}
		}
	}

	// Moves the object from one moving manager to another.
	void IMoving::setMovingManager(IMovingManager* _iMovingManager)
	{
		if (iMovingManager != 0)
		{
			iMovingManager->remove(this);
		}
		iMovingManager = _iMovingManager;
		if (_iMovingManager != 0 && stepsToSleep > 0)
		{
			onCanAggregateChanged(false);
			if (iMovingManager != 0)
			{
				IMoving* m = this;
				iMovingManager->moving.insert(m);
			}
		}
	}

	namespace Reflection
	{
		ClassDescriptor::ClassDescriptor()
		    : Descriptor("<<<ROOT>>>"),
		      PropertyContainer(NULL),
		      SignalContainer(NULL),
		      FunctionContainer(NULL),
		      derivedClasses(),
		      base(NULL)
		{
		}

		// Reports whether the given class or one of its bases declares this member.
		bool MemberDescriptor::isMemberOf(const ClassDescriptor& classDescriptor) const
		{
			const ClassDescriptor* p = &classDescriptor;
			do
			{
				if (p == &owner)
					return true;
				p = p->getBase();
			} while (p != &ClassDescriptor::rootDescriptor());

			return false;
		}

		bool MemberDescriptor::isMemberOf(const DescribedBase* instance) const
		{
			return isMemberOf(instance->getDescriptor());
		}

// INFERRED: no address recorded yet for these three.

		bool ClassDescriptor::operator==(const ClassDescriptor& other) const
		{
			return this == &other;
		}

		bool ClassDescriptor::operator!=(const ClassDescriptor& other) const
		{
			return this != &other;
		}

		bool ClassDescriptor::lockedDown = false;

		static std::vector<ClassDescriptor*>& allClassesData()
		{
			static std::vector<ClassDescriptor*> result;
			return result;
		}

		static void initAllClasses()
		{
			allClassesData();
		}

		// Returns the global list of class descriptors, created once.
		std::vector<ClassDescriptor*>& allClassDescriptors()
		{
			static boost::once_flag flag = BOOST_ONCE_INIT;
			boost::call_once(&initAllClasses, flag);
			return allClassesData();
		}

		static bool compareNames(const ClassDescriptor* a, const ClassDescriptor* b)
		{
			return a->name < b->name;
		}

		// Registers a derived class under its base and in the sorted global class list.
		ClassDescriptor::ClassDescriptor(ClassDescriptor& base, const char* name)
		    : Descriptor(name),
		      PropertyContainer(&base),
		      SignalContainer(&base),
		      FunctionContainer(&base),
		      derivedClasses(),
		      base(&base)
		{
			RBXASSERT(!lockedDown);

			boost::recursive_mutex::scoped_lock lock(sync());
			std::vector<ClassDescriptor*>::iterator bound =
			    std::lower_bound(base.derivedClasses.begin(), base.derivedClasses.end(), this, compareNames);
			base.derivedClasses.insert(bound, this);
			std::vector<ClassDescriptor*>::iterator iter = allClassDescriptors().begin();
			while (iter != allClassDescriptors().end())
			{
				ClassDescriptor* desc = *iter;
				if (Name::compare(this->name, desc->name) < 0)
					break;
				++iter;
			}
			allClassDescriptors().insert(iter, this);
		}

// TypedPropertyDescriptor<T> virtual members for the enum and object-pointer property types whose `template class`
// instantiation emits only the vtable. Enum members go through EnumDesc<E>; pointer members forward to the getset
// and are inert for text/XML. No exe address is known.

#define RBX_ENUM_TPD(E)                                                                                                \
		template <> bool TypedPropertyDescriptor<E>::isWriteOnly() const { return getset->isWriteOnly(); }                 \
	template <> void TypedPropertyDescriptor<E>::getVariant(const DescribedBase* instance, Value& value) const         \
		{                                                                                                                  \
		value = (int)getset->getValue(instance);                                                                       \
		}                                                                                                                  \
	template <> void TypedPropertyDescriptor<E>::setVariant(DescribedBase* instance, const Value& value) const         \
		{                                                                                                                  \
		getset->setValue(instance, (E)value.get<int>());                                                               \
		}                                                                                                                  \
	template <> std::string TypedPropertyDescriptor<E>::getStringValue(const DescribedBase* instance) const            \
		{                                                                                                                  \
		return EnumDesc<E>::singleton().convertToString(getValue(instance));                                           \
		}                                                                                                                  \
	template <>                                                                                                        \
	bool TypedPropertyDescriptor<E>::setStringValue(DescribedBase* instance, const std::string& text) const            \
		{                                                                                                                  \
		E v;                                                                                                           \
		if (EnumDesc<E>::singleton().convertToValue(text, v))                                                          \
			{                                                                                                              \
			getset->setValue(instance, v);                                                                             \
			return true;                                                                                               \
			}                                                                                                              \
		return false;                                                                                                  \
		}                                                                                                                  \
	template <> void TypedPropertyDescriptor<E>::writeValue(const DescribedBase* instance, XmlElement* element) const  \
		{                                                                                                                  \
		element->setValue((int)getValue(instance));                                                                    \
		}                                                                                                                  \
	template <>                                                                                                        \
	void TypedPropertyDescriptor<E>::readValue(DescribedBase* instance, const XmlElement* element,                     \
											   IReferenceBinder& binder) const                                         \
		{                                                                                                                  \
		if (!element->isXsiNil())                                                                                      \
			{                                                                                                              \
			int v;                                                                                                     \
			if (element->getValue(v))                                                                                  \
				getset->setValue(instance, (E)v);                                                                      \
			}                                                                                                              \
		}

		RBX_ENUM_TPD(Controller::ControllerType)
		RBX_ENUM_TPD(DebugSettings::ErrorReporting)
		RBX_ENUM_TPD(Debugable::AssertAction)
		RBX_ENUM_TPD(Feature::InOut)
		RBX_ENUM_TPD(Feature::LeftRight)
		RBX_ENUM_TPD(Feature::TopBottom)
		RBX_ENUM_TPD(NetworkSettings::PhysicsReceiveMethod)
		RBX_ENUM_TPD(NetworkSettings::PhysicsSendMethod)
		RBX_ENUM_TPD(NormalId)
		RBX_ENUM_TPD(SpecialShape::MeshType)

		// Type::singleton<T>: an enum property's Type is its EnumDesc; object pointers share the generic "Object"
		// reference type (INFERRED).
#define RBX_ENUM_TYPE(E) template<> const Type& Type::singleton<E>() { return EnumDesc<E>::singleton(); }
#define RBX_PTR_TYPE(P)                                                                                                \
		template <> const Type& Type::singleton<P>()                                                                       \
		{                                                                                                                  \
		static Type type("Object", typeid(P));                                                                         \
		return type;                                                                                                   \
		}
		RBX_ENUM_TYPE(Controller::ControllerType)
		RBX_ENUM_TYPE(DebugSettings::ErrorReporting)
		RBX_ENUM_TYPE(Debugable::AssertAction)
		RBX_ENUM_TYPE(Feature::InOut)
		RBX_ENUM_TYPE(Feature::LeftRight)
		RBX_ENUM_TYPE(Feature::TopBottom)
		RBX_ENUM_TYPE(NetworkSettings::PhysicsReceiveMethod)
		RBX_ENUM_TYPE(NetworkSettings::PhysicsSendMethod)
		RBX_ENUM_TYPE(NormalId)
		RBX_ENUM_TYPE(SpecialShape::MeshType)
		RBX_PTR_TYPE(Hole*)
		RBX_PTR_TYPE(Instance*)
		RBX_PTR_TYPE(PartInstance*)

		FunctionDescriptor::FunctionDescriptor(ClassDescriptor& classDescriptor, const char* name, Security security)
		    : MemberDescriptor(classDescriptor, name, "Function"),
		      security(security)
		{
			classDescriptor.FunctionContainer::declare(this);
		}

		Tuple::Tuple(const Tuple& other) : values(other.values) {}

		Tuple::~Tuple() {}
	}

	namespace Lua
	{
		// Creates a tracked registry reference to a Lua thread and links it into that state's ref list.
		ThreadRef::ThreadRef(lua_State* thread)
		    : sync(syncSingleton),
		      node(NULL),
		      previous(NULL),
		      next(NULL),
		      L(thread),
		      threadId(0)
		{
			boost::mutex::scoped_lock lock(*sync);

			node = Node::get(thread).get();
			addToNode();
			addRef();
		}

		// Copies a thread reference, adding its own registry ref and list entry.
		ThreadRef::ThreadRef(const ThreadRef& other) : sync(syncSingleton), node(other.node), L(other.L)
		{
			boost::mutex::scoped_lock lock(*sync);

			addRef();
			addToNode();
		}

		ThreadRef::~ThreadRef()
		{
			reset();
		}

		// Unlinks the reference and releases its Lua registry entry.
		void ThreadRef::reset()
		{
			boost::mutex::scoped_lock lock(*sync);

			removeFromNode();
			removeRef();
		}

		// Releases the old thread and takes a new registry reference to the other one.
		ThreadRef& ThreadRef::operator=(const ThreadRef& other)
		{
			if (L != other.L)
			{
				boost::mutex::scoped_lock lock(*sync);

				removeRef();
				L = other.L;

				if (L)
				{
					lua_pushthread(L);
					threadId = luaL_ref(L, LUA_REGISTRYINDEX);
				}
			}

			if (node != other.node)
			{
				boost::mutex::scoped_lock lock(*sync);

				removeFromNode();

				node = other.node;
				addToNode();
			}

			return *this;
		}

		// Releases the old function ref, then copies the thread and takes a new ref to the other function.
		// FunctionRef::operator=.
		FunctionRef& FunctionRef::operator=(const FunctionRef& other)
		{
			if (thread() != NULL)
			{
				luaL_unref(thread(), LUA_REGISTRYINDEX, functionId);
			}

			ThreadRef::operator=(other);

			if (thread() == NULL)
			{
				functionId = 0;
			}
			else
			{
				lua_rawgeti(thread(), LUA_REGISTRYINDEX, other.functionId);

				functionId = luaL_ref(thread(), LUA_REGISTRYINDEX);
			}

			return *this;
		}

		// Creates the per-state ref list node and stores it in the Lua globals.
		ThreadRef::NodePtr ThreadRef::Node::create(lua_State* thread)
		{
			lua_pushlightuserdata(thread, RBX_LUA_GLOBAL_THREADREFNODE);
			ThreadRef::NodePtr* newPtr = NodeBridge::pushNewObject(thread);
			lua_settable(thread, LUA_GLOBALSINDEX);

			*newPtr = ThreadRef::NodePtr(new Node());
			return *newPtr;
		}

		// Unrefs the held Lua thread and clears the reference.
		void ThreadRef::removeRef()
		{
			if (L)
			{
				lua_unref(L, threadId);
				threadId = 0;
				L = NULL;
			}
		}

		template<>
		int ThreadRef::NodeBridge::on_index(const ThreadRef::NodePtr& object, const char* name, lua_State* L)
		{
			throw std::runtime_error(G3D::format("%s is not a valid member", name));
		}

		// ThreadRef::removeRef inlined after the function reference is released.
		void FunctionRef::removeRef()
		{
			if (functionId && !empty())
			{
				lua_unref(thread(), functionId);
				functionId = 0;
			}

			ThreadRef::removeRef();
		}

		void lua_pushfunction(lua_State* L, const FunctionRef& function)
		{
			lua_rawgeti(L, LUA_REGISTRYINDEX, function.functionId);
		}

		// Releases every reference in this state's list and detaches them.
		void ThreadRef::Node::eraseAllRefs()
		{
			boost::mutex::scoped_lock lock(*sync);

			for (ThreadRef* ref = first; ref; ref = ref->next)
			{
				ref->removeRef();
				ref->node = NULL;
			}

			first = NULL;
		}

		ThreadRef::Node::~Node()
		{
			eraseAllRefs();
		}

		FunctionRef::FunctionRef(const FunctionRef& other) : ThreadRef(other)
		{
			if (empty())
			{
				functionId = 0;
			}
			else
			{
				lua_getref(thread(), other.functionId);
				functionId = luaL_ref(thread(), LUA_REGISTRYINDEX);
			}
		}

		// Looks up the ref list node stored in the Lua state's globals.
		ThreadRef::NodePtr ThreadRef::Node::get(lua_State* thread)
		{
			lua_pushlightuserdata(thread, RBX_LUA_GLOBAL_THREADREFNODE);
			lua_gettable(thread, LUA_GLOBALSINDEX);
			ThreadRef::NodePtr& node = NodeBridge::getObject(thread, lua_gettop(thread));
			lua_pop(thread, 1);
			return node;
		}

		FunctionRef::FunctionRef(lua_State* thread, int functionIndex) : ThreadRef(thread)
		{
			lua_pushvalue(thread, functionIndex);
			functionId = luaL_ref(thread, LUA_REGISTRYINDEX);
		}

		FunctionRef::~FunctionRef()
		{
			if (functionId && !empty())
				lua_unref(thread(), functionId);
		}
	}
}

// Boost.Signals library

// Copyright Douglas Gregor 2001-2004. Use, modification and
// distribution is subject to the Boost Software License, Version
// 1.0. (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

// For more information, see http://www.boost.org

namespace boost
{
	namespace BOOST_SIGNALS_NAMESPACE
	{
		namespace detail
		{
			// Creates the connection object that ties a slot to its signal so it can be disconnected.
			void slot_base::create_connection()
			{
				// Create a new connection object
				basic_connection* con = new basic_connection();

				/* nothrow */ {
					// The signal portion isn't really necessary, except that we need a
					// signal for the connection to be connected.
					con->signal = static_cast<void*>(this);
					con->signal_data = 0;
					con->blocked_ = false;
					con->signal_disconnect = &bound_object_destructed;
				}

				// This connection watches for destruction of bound objects. Note
				// that the reset routine will delete con if an allocation throws
				data->watch_bound_objects.reset(con);

				// We create a scoped connection, so that exceptions thrown while
				// adding bound objects will cause a cleanup of the bound objects
				// already connected.
				scoped_connection safe_connection(data->watch_bound_objects);

				// Now notify each of the bound objects that they are connected to this
				// slot.
				for (std::vector<const trackable*>::iterator i = data->bound_objects.begin();
				    i != data->bound_objects.end(); ++i)
				{
					// Notify the object that the slot is connecting to it
					BOOST_SIGNALS_NAMESPACE::detail::bound_object binding;
					(*i)->signal_connected(data->watch_bound_objects, binding);

					// This will notify the bound object that the connection just made
					// should be disconnected if an exception is thrown before the
					// end of this iteration
					BOOST_SIGNALS_NAMESPACE::detail::auto_disconnect_bound_object disconnector(binding);

					// Add the binding to the list of bindings for the connection
					con->bound_objects.push_back(binding);

					// The connection object now knows about the bound object, so if an
					// exception is thrown later the connection object will notify the
					// bound object of the disconnection automatically
					disconnector.release();
				}

				// No exceptions will be thrown past this point.
				safe_connection.release();

				data->watch_bound_objects.set_controlling(true);
			}
		} // end namespace detail
	} // end namespace BOOST_SIGNALS_NAMESPACE
} // end namespace boost

namespace RBX
{
	namespace Reflection
	{
		// Returns the value as a Lua function reference, treating an empty value as a null function.
		template<>
		Lua::FunctionRef& Value::convert<Lua::FunctionRef>()
		{
			if (isType<void>())
			{
				value = Lua::FunctionRef();
				_type = &Type::singleton<Lua::FunctionRef>();
			}
			Lua::FunctionRef* result = boost::any_cast<Lua::FunctionRef>(&value);
			if (!result)
				throw std::runtime_error("Unable to cast value to RBX::Lua::FunctionRef");
			return *result;
		}
	}

	char sScript[] = "Script";           // doDeclare / getClassName 00586310
	char sLocalScript[] = "LocalScript"; // getClassName 005863c0

	// DescribedCreatable(Arg0Type) is defined inline in reflection/reflection.h.
}

using namespace RBX;

const Reflection::PropDescriptor<Script, std::string> Script::prop_EmbeddedSourceCode(
    "Source", "Data", &Script::getEmbeddedCode, &Script::setEmbeddedCode, Reflection::PropertyDescriptor::STANDARD);
const Reflection::PropDescriptor<Script, ContentId> Script::prop_SourceCodeId(
    "LinkedSource", "Data", &Script::getScriptId, &Script::setScriptId, Reflection::PropertyDescriptor::STANDARD);
Reflection::BoundProp<bool, true> Script::prop_Disabled(
    "Disabled", "Behavior", &Script::disabled, Reflection::PropertyDescriptor::STANDARD);

static boost::shared_ptr<const std::string> helloWorld;
static boost::once_flag flagInitScriptCpp = BOOST_ONCE_INIT;

void initScriptCpp() // 005862a0 (boost::call_once target)
{
	helloWorld.reset(new std::string("print(\"Hello world!\")\r\n"));
}

Script::Script()
    : DescribedCreatable("Script"),
      disabled(false),
      owner(NULL)
{
	boost::call_once(&initScriptCpp, flagInitScriptCpp);
	embeddedSource = helloWorld;
}

LocalScript::LocalScript()
{
	setName("LocalScript");
}

Script::~Script()
{
}

LocalScript::~LocalScript()
{
}

// Replaces the inline source code and notifies.
void Script::setEmbeddedCode(const std::string& value)
{
	if (getEmbeddedCode() != value)
	{
		embeddedSource.reset(new std::string(value));
		raisePropertyChanged(prop_EmbeddedSourceCode);
	}
}

// Sets the source content id, fetches it and notifies.
void Script::setScriptId(const ContentId& value)
{
	if (getScriptId() != value)
	{
		scriptId = value;
		requestCode();
		raisePropertyChanged(prop_SourceCodeId);
	}
}

// Finds the nearest ancestor that will run the script and moves ownership to it.
void Script::onAncestorChanged(const AncestorChanged& event)
{
	Instance::onAncestorChanged(event);
	IScriptOwner* newOwner = NULL;
	Instance* parent = this->getParent();
	while (parent)
	{
		IScriptOwner* parentOwner = dynamic_cast<IScriptOwner*>(parent);
		if (parentOwner)
		{
			newOwner = parentOwner->scriptShouldRun(this);
			if (newOwner)
				break;
		}
		parent = parent->getParent();
	}
	if (newOwner != owner)
	{
		if (owner)
			owner->releaseScript(this);
		owner = newOwner;
		ScriptContext* sc = ServiceProvider::find<ScriptContext>(this);
		if (sc)
		{
			sc->removeScript(this);
			if (owner)
				owner->runScript(this, sc);
		}
	}
}

// Removes the script from the old script context and prefetches source for the new one.
void Script::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
{
	if (ScriptContext* sc = ServiceProvider::find<ScriptContext>(oldProvider))
	{
		sc->removeScript(this);
	}
	if (newProvider)
		requestCode(); // prefetch the script source when entering a provider
}

// INFERRED: ContentProvider::requestContentString (00562730, exact) is not declared

CString applicationBaseUrlText;

namespace RBX
{
// INFERRED: sub_0049a260 (placeholder name for 0049a260)

// INFERRED: sub_005c0e50 (placeholder name for 005c0e50)

// INFERRED: no class header was provided. Vtable slots are written through unknown-global vtable symbols at the offsets shown in the disassembly.

	bool Script::askSetParent(const Instance*) const
	{
		return true;
	}

	void IScriptOwner::runScript(Script*, ScriptContext*) {}

	void IScriptOwner::releaseScript(Script*) {}

	// Returns the source, either embedded or fetched by content id.
	boost::shared_ptr<const std::string> Script::requestCode()
	{
		if (scriptId.isNull())
			return embeddedSource;
		if (ContentProvider* provider = ServiceProvider::create<ContentProvider>(this))
			return provider->getContentString(scriptId);
		return boost::shared_ptr<const std::string>();
	}

	namespace Lua
	{
		YieldingThreads::YieldingThreads(ScriptContext* context) : context(context) {}

		void YieldingThreads::queueWaiter(lua_State* L)
		{
			queueWaiter(L, 0.0);
		}

		void YieldingThreads::queueWaiter(lua_State* L, double delay)
		{
			RobloxExtraSpace::get(L)->yieldCaptured = true;
			waitingThreads.push_back(WaitingThread(L, delay));
		}

		// Advances waiting script threads by the heartbeat and resumes those whose wait has ended.
		void YieldingThreads::resume(Heartbeat heartbeat)
		{
			if (waitingThreads.empty())
				return;
			std::vector<WaitingThread> copy = waitingThreads;
			waitingThreads.erase(waitingThreads.begin(), waitingThreads.end());
			for (std::vector<WaitingThread>::iterator it = copy.begin(); it != copy.end(); ++it)
			{
				if (it->thread->empty())
					continue;
				it->elapsedTime += heartbeat.step;
				if (it->elapsedTime < it->requestedDelay)
				{
					waitingThreads.push_back(*it);
					continue;
				}
				lua_State* L = it->thread->thread();
				const int oldTop = lua_gettop(L);
				lua_pushnumber(L, it->elapsedTime);
				lua_pushnumber(L, heartbeat.time);
				context->resume(L, 2);
				lua_settop(L, oldTop);
			}
		}
	} // namespace Lua
}

void LuaAllocator::getHeapStats(size_t& bytes, size_t& blocks) const
{
	bytes = heapSize;
	blocks = heapCount;
}

namespace RBX
{
	// Shows a stopwatch stat as its smoothed time, with frames per second when above zero.
	template<>
	void Stats::Item::formatValue<G3D::Stopwatch>(const G3D::Stopwatch& sw)
	{
		val = sw.smoothElapsedTime();
		if (sw.smoothElapsedTime() > 0)
		{
			std::string t = Log::formatTime(sw.smoothElapsedTime());
			sValue = G3D::format("%s (%.3gfps)", t.c_str(), 1.0 / sw.smoothElapsedTime());
		}
		else
		{
			sValue = Log::formatTime(sw.smoothElapsedTime());
		}
	}
}

// LuaAllocator::realloc.

void LuaAllocator::clearHeapMax()
{
	maxHeapSize = 0;
	maxHeapCount = 0;
}

// LuaAllocator::getHeapStats, the four fields +0x0 / +0x4 / +0x8 / +0xc in order.
void LuaAllocator::getHeapStats(size_t& heapSize, size_t& heapCount, size_t& maxHeapSize, size_t& maxHeapCount) const
{
	heapSize = this->heapSize;
	heapCount = this->heapCount;
	maxHeapSize = this->maxHeapSize;
	maxHeapCount = this->maxHeapCount;
}

// Reallocates a Lua block, moving it between the two size pools and the malloc heap.
template<int a, int b>
void* bucketRealloc(void* ptr, size_t osize, size_t nsize)
{
	void* result;

	if (nsize > b)
	{
		if (osize <= b && osize)
		{
			result = malloc(nsize);
			memcpy(result, ptr, osize);

			if (osize > a)
				boost::singleton_pool<LuaAllocator, b>::free(ptr);
			else
				boost::singleton_pool<LuaAllocator, a>::free(ptr);
		}
		else
		{
			result = realloc(ptr, nsize);
		}
	}
	else
	{
		if (nsize > a)
		{
			if (osize > b)
			{
				result = boost::singleton_pool<LuaAllocator, b>::malloc();
				memcpy(result, ptr, nsize);
				free(ptr);
			}
			else
			{
				if (osize > a)
				{
					result = ptr;
				}
				else
				{
					result = boost::singleton_pool<LuaAllocator, b>::malloc();

					if (osize > 0)
					{
						memcpy(result, ptr, osize);
						boost::singleton_pool<LuaAllocator, a>::free(ptr);
					}
				}
			}
		}
		else
		{
			if (nsize > 0)
			{
				if (osize > b)
				{
					result = boost::singleton_pool<LuaAllocator, a>::malloc();
					memcpy(result, ptr, nsize);
					free(ptr);
				}
				else if (osize > a)
				{
					result = boost::singleton_pool<LuaAllocator, a>::malloc();
					memcpy(result, ptr, nsize);
					boost::singleton_pool<LuaAllocator, b>::free(ptr);
				}
				else if (osize > 0)
				{
					result = ptr;
				}
				else
				{
					result = boost::singleton_pool<LuaAllocator, a>::malloc();
				}
			}
			else
			{
				if (osize > b)
				{
					free(ptr);
				}
				else if (osize > a)
				{
					boost::singleton_pool<LuaAllocator, b>::free(ptr);
				}
				else if (osize > 0)
				{
					boost::singleton_pool<LuaAllocator, a>::free(ptr);
				}

				result = 0;
			}
		}
	}

	return result;
}

// Lua allocation hook: reallocates through the pools and tracks current and peak heap use.
void* LuaAllocator::alloc(void* ptr, size_t osize, size_t nsize)
{
	void* result = bucketRealloc<16, 32>(ptr, osize, nsize);

	heapSize += (nsize - osize);

	if (osize == 0)
		heapCount++;

	if (nsize == 0)
		heapCount--;

	maxHeapSize = std::max<size_t>(maxHeapSize, heapSize);
	maxHeapCount = std::max<size_t>(maxHeapCount, heapCount);

	return result;
}

LuaAllocator::LuaAllocator() : heapSize(0), heapCount(0), maxHeapSize(0), maxHeapCount(0) {}

void* LuaAllocator::alloc(void* ud, void* ptr, size_t osize, size_t nsize)
{
	return static_cast<LuaAllocator*>(ud)->alloc(ptr, osize, nsize);
}

// the 2008 ReadNormQuat (signs picked by ?:) comes from the 2008 RakNet header

namespace RBX
{
	namespace Network
	{
		InterpolatingPhysicsReceiver::InterpolatingPhysicsReceiver(Replicator* replicator)
			: replicator(replicator)
		{
		}

		// Reads a timestamped transform and motor angles into the part's history ring buffer.
		void InterpolatingPhysicsReceiver::PartItem::receive(RakNet::BitStream& bitStream, unsigned int timestamp, ModelInstance* character)
		{
			head = (head + 9) % 8;
			if (count < 8)
				count++;

			History& item = history[head];
			item.timestamp = timestamp;

			IPhysicsSender::readPosition(bitStream, item.frame.translation);

			Quaternion q;
			if (!bitStream.ReadNormQuat(q.w, q.x, q.y, q.z))
				throw std::runtime_error("Failed to read Quaternion");
			q.toRotationMatrix(item.frame.rotation);

			unsigned char numMotors;
			bitStream >> numMotors;
			if (numMotors > 50 && NetworkSettings::singleton().printPhysicsErrors)
				StandardOut::singleton()->print(MESSAGE_WARNING, "Physics-in has %d motors", numMotors);

			int n = numMotors;
			item.motorAngles.resize(n, 0.0f);
			for (int i = 0; i < n; i++)
			{
				unsigned char value;
				bitStream >> value;
				float angle = Math::rotationFromByte(value);
				item.motorAngles[i] = angle;
			}

			if (character && part && part->isDescendentOf(character))
			{
				interval = 0.0;
			}
			else if (count >= 2)
			{
				const History& previous = history[(head + 7) % 8];
				double delta = static_cast<unsigned int>(item.timestamp - previous.timestamp);
				if (delta > interval)
					interval = interval * 0.2 + delta * 0.8;
				else
					interval = interval * 0.8 + delta * 0.2;
			}
		}

		// Reads a physics packet and feeds each part's update into its interpolation history.
		void InterpolatingPhysicsReceiver::receivePacket(RakNet::BitStream& bitStream, unsigned int timeStamp)
		{
			PartItems::nth_index<0>::type& index = items.get<0>();

			Player* player = replicator->findTargetPlayer();
			ModelInstance* character = player ? player->getCharacter() : NULL;

			while (true)
			{
				boost::shared_ptr<PartInstance> part;

				Instance* instance;
				Guid::Data id;
				if (replicator->deserializeInstanceRef(bitStream, instance, id))
				{
					if (!instance)
						return;
					part = shared_from_polymorphic_downcast<PartInstance>(instance);
				}
				else if (NetworkSettings::singleton().printPhysicsErrors)
				{
					StandardOut::singleton()->print(MESSAGE_WARNING, "Physics-in of unidentified %s", id.readableString(4).c_str());
				}

				if (part)
				{
					if (!PartInstance::nonNullInWorkspace(part))
					{
						if (NetworkSettings::singleton().printPhysicsErrors)
							StandardOut::singleton()->print(MESSAGE_INFO, "Physics-in of part not in workspace %s", id.readableString(4).c_str());
						part.reset();
					}
					else if (!part->getPrimitive()->getAssembly())
					{
						if (NetworkSettings::singleton().printPhysicsErrors)
							StandardOut::singleton()->print(MESSAGE_INFO, "Physics-in of primitive with no assembly %s", id.readableString(4).c_str());
						part.reset();
					}
					else if (part->getPrimitive()->getAssembly()->getAnchored())
					{
						if (NetworkSettings::singleton().printPhysicsErrors)
							StandardOut::singleton()->print(MESSAGE_INFO, "Physics-in of anchored assembly %s", id.readableString(4).c_str());
						part.reset();
					}
				}

				PartItems::nth_index<0>::type::iterator it = index.find(part);
				if (it != index.end())
				{
					index.modify(it, boost::bind(&PartItem::receive, _1, boost::ref(bitStream), timeStamp, character));
				}
				else
				{
					PartItem item(part);
					item.receive(bitStream, timeStamp, character);
					if (part)
						index.insert(item);
				}
			}
		}

		// Blends the part's transform and motor angles between two snapshots.
		void InterpolatingPhysicsReceiver::PartItem::interpolate(const History& from, const History& to, float alpha)
		{
			part->setPhysics(from.frame.lerp(to.frame, alpha));
			if (from.motorAngles.size() == to.motorAngles.size())
			{
				Assembly* assembly = part->getPrimitive()->getAssembly();
				if (assembly && assembly->numMotors() == from.motorAngles.size())
				{
					for (unsigned int i = 0; i < from.motorAngles.size(); i++)
						assembly->getMotor(i)->setCurrentAngle(G3D::lerp(from.motorAngles[i], to.motorAngles[i], alpha));
				}
			}
		}

		void InterpolatingPhysicsReceiver::PartItem::setPosition(const History& history)
		{
			part->setPhysics(history.frame);
			Assembly* assembly = part->getPrimitive()->getAssembly();
			if (assembly && assembly->numMotors() == history.motorAngles.size())
			{
				for (unsigned int i = 0; i < history.motorAngles.size(); i++)
					assembly->getMotor(i)->setCurrentAngle(history.motorAngles[i]);
			}
		}

		// Positions a part for the given time from its history, returning false when it should be dropped.
		bool InterpolatingPhysicsReceiver::PartItem::step(unsigned int time)
		{
			if (part->getDragging())
				return false;
			if (!part->getPrimitive()->getAssembly())
				return false;
			if (count == 0)
				return true;
			if (count == 1)
			{
				setPosition(history[head]);
				return true;
			}

			double t = time - interval;
			const History* newer = NULL;
			for (int i = 0; i < count; i++)
			{
				const History& item = history[(head + 8 - i) % 8];
				if (!(item.timestamp > t))
				{
					if (newer)
					{
						interpolate(item, *newer, static_cast<float>(t - item.timestamp) / static_cast<unsigned int>(newer->timestamp - item.timestamp));
						return true;
					}
					newer = &item;
					break;
				}
				newer = &item;
			}
			setPosition(*newer);
			return true;
		}

		InterpolatingPhysicsReceiver::PartItem::PartItem(const boost::shared_ptr<PartInstance>& part)
		    : part(part),
		      interval(0.0),
		      head(0),
		      count(0)
		{
		}

		// Steps every tracked part and erases those that are finished.
		void InterpolatingPhysicsReceiver::step(unsigned int time)
		{
			PartItems::nth_index<0>::type& index = items.get<0>();
			PartItems::nth_index<0>::type::iterator it = index.begin();
			PartItems::nth_index<0>::type::iterator end = index.end();
			while (it != end)
			{
				if (!const_cast<PartItem&>(*it).step(time))
					it = index.erase(it);
				else
					++it;
			}
		}
	}
}
#pragma float_control(pop)
