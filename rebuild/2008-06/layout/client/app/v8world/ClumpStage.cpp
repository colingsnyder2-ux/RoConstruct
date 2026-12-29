// ClumpStage.cpp
// Clump, assembly, tree physics stages and reflection class/object descriptors.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/ClumpStage.h"
#include "v8world/Joint.h"
#include "v8world/Primitive.h"
#include "v8world/SleepStage.h"
#include "v8world/CleanStage.h"
#include "v8world/JointStage.h"

#include "v8world/AssemblyStage.h"
#include "v8world/SimJobStage.h"
#include "v8kernel/Kernel.h"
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
}

#include "reflection/Metadata.h"
#include "Network/NetworkSettings.h"
#include "v8datamodel/DebugSettings.h"
#include "v8datamodel/Feature.h"
#include "v8datamodel/SpecialShape.h"

namespace RBX
{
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
}
