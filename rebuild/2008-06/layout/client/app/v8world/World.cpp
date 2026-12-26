#define RBX_PROFILING_MARK_NOINLINE
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#undef _RELEASEASSERT
#define NATIVE_WORLD_LAYOUT
#include "v8world/Joints2008.h"
#include "v8world/Primitive2008.h"
#include "v8world/World2008.h"
#include "v8world/ContactManager2008.h"
#include "v8world/CleanStage2008.h"
#define NATIVE_CLUMP_DECL // the native 2008 RBX::Clump / RBX::Assembly (assemblyPrimBegin 005e5fa0 / End 005e5fc0)
#include "v8world/SleepStage2008.h" // SleepStage::getAwakeAssemblies for computeFallen 005e9c40
#include "LocalBackpack2008/LocalBackpack2008.h"
#include "v8datamodel/PhysicsService.h"
#include "v8datamodel/DebugSettings.h"
#include "v8kernel/Connector2008.h"
#include "v8world/SpatialHash2008.h"

namespace RBX
{
	// v8world/Primitive.h, which cannot be combined with Primitive2008.h). 0064d410 ?canJoin@JointBuilder@RBX@@SAPAVJoint@2@PAVPrimitive@2@0@Z.
	class JointBuilder
	{
	public:
		static Joint* canJoin(Primitive* p0, Primitive* p1);
	};

	static bool inIgnoreGroup(std::set<Primitive*>* ignoreGroup, Primitive* p)
	{
		return ignoreGroup != NULL && ignoreGroup->find(p) != ignoreGroup->end();
	}

	// 005ea4d0
	void World::createJoints(Primitive* p, std::set<Primitive*>* ignoreGroup)
	{
		this->numLinkCalls++;
		this->tempPrimitives.fastClear();
		this->contactManager->getPrimitivesTouchingExtents(p->getFastFuzzyExtents(), p, this->tempPrimitives);

		for (int i = 0; i < this->tempPrimitives.length(); i++)
		{
			Primitive* currentPrim = this->tempPrimitives[i];

			if (!inIgnoreGroup(ignoreGroup, currentPrim))
			{
				if (!Primitive::getJoint(p, currentPrim))
				{
					Joint* canJoin = JointBuilder::canJoin(p, currentPrim);
					if (canJoin)
					{
						this->insertJoint(canJoin);
						this->inJointNotification = true;
						Notifier<World, AutoJoin>::raise(AutoJoin(canJoin));
						this->inJointNotification = false;
					}
				}
			}
		}
	}

	// 005ea3f0
	void World::destroyJoints(Primitive* p, std::set<Primitive*>* ignoreGroup)
	{
		for (int i = p->getNumJoints() - 1; i >= 0; i--)
		{
			Joint* j = p->getJoint(i);
			Joint::JointType jointType = j->getJointType();
			if (jointType != Joint::FREE_JOINT && jointType != Joint::ANCHOR_JOINT)
			{
				Primitive* otherPrim = j->otherPrimitive(p);
				if (!inIgnoreGroup(ignoreGroup, otherPrim))
				{
					this->inJointNotification = true;
					Notifier<World, AutoDestroy>::raise(AutoDestroy(j));
					this->inJointNotification = false;
				}
			}
		}
	}

	// Primitive::setCoordinateFrame 005e8200, call at 005e8287): Assembly::assemblyPrimEnd 005e5fc0, then
	// assemblyPrimBegin 005e5fa0, each primitive (++ 00647640) passed to
	// ContactManager::onPrimitiveExtentsChanged 0060cc50 through contactManager (+0x84).
	void World::onAssemblyExtentsChanged(Assembly* a)
	{
		PrimIterator end = a->assemblyPrimEnd();

		for (PrimIterator it = a->assemblyPrimBegin(); it != end; ++it)
		{
			contactManager->onPrimitiveExtentsChanged(*it);
		}
	}

	// World::step 005e9fd0): breakableJoints (+0xc4) walked with the iterator advanced before the test (++ 005e9340),
	// IPipelined::inKernel (currentStage slot 1 == 7, the kernel-stages StageType numbering) and Joint slot 7 isBroken,
	// then AutoDestroy raised on the +0x20 base (005e99d0) under inJointNotification (+0xa5).
	void World::doBreakJoints()
	{
		std::set<Joint*>::iterator it = breakableJoints.begin();

		while (it != breakableJoints.end())
		{
			Joint* joint = *it;
			++it;

			if (joint->inKernel() && joint->isBroken())
			{
				this->inJointNotification = true;
				Notifier<World, AutoDestroy>::raise(AutoDestroy(joint));
				this->inJointNotification = false;
			}
		}
	}

	// INFERRED: file-local helper (no code of its own): the 2008 moving test of an assembly (SleepInfo +0x18 behind a NULL
	// test, states AWAKE 3 / RECURSIVE_WAKE_PENDING 1 / WAKE_PENDING 2 in that order, as the SleepStage isMoving inline).
	static inline bool assemblyIsMoving(Assembly* a)
	{
		int state = AssemblyLayout::getSleepStatus(a);
		return state == 3 || state == 1 || state == 2;
	}

	// 005e9550 (`ret 4`, caller World::step 005ea193); see World2008.h.
	void World::sub_005e9550(int unused)
	{
		for (int i = 0; i < primitives.size(); i++)
		{
			Primitive* p = primitives[i];
			Assembly* a = p->getAssembly();
			if (!a)
				continue;
			bool moving = assemblyIsMoving(a);

			if (moving && p != a->getRootClump()->getRootPrimitive())
				continue;

			p->getCoordinateFrame();

			if (!moving)
				p->getFastFuzzyExtents();
		}
	}

	// 005e9bb0 (caller World::step 005e9fd0 inside a Profiling::Mark); see World2008.h.
	void World::sub_005e9bb0()
	{
		unknownB8.resize(0);

		for (int i = 0; i < primitives.size(); i++)
		{
			Primitive* p = primitives[i];
			Assembly* a = p->getAssembly();
			if (!a)
				continue;

			if (assemblyIsMoving(a))
			{
				unknownB8.append(p);

				if (p != a->getRootClump()->getRootPrimitive())
					p->getCoordinateFrame();

				p->getFastFuzzyExtents();
			}
		}
	}

	// findStage(SLEEP_STAGE 5) from the first stage (+0x88), the awake assemblies (+0x120), the assembly root primitive's
	// getCoordinateFrame 005e82c0 translation.y (+0x28) against [0083f8a0], then assemblyPrimEnd 005e5fc0 /
	// assemblyPrimBegin 005e5fa0 / ++ 00647640 and the inline G3D::Array::append.
	void World::computeFallen(G3D::Array<Primitive*>& fallen) const
	{
		const SleepStage::AssemblySet& awake =
		    static_cast<SleepStage*>(jointStage->findStage(IStage::SLEEP_STAGE))->getAwakeAssemblies();

		for (SleepStage::AssemblySet::const_iterator cIt = awake.begin(); cIt != awake.end(); cIt++)
		{
			Assembly* assembly = *cIt;

			if (assembly->getRootClump()->getRootPrimitive()->getCoordinateFrame().translation.y < -500.0f)
			{
				PrimIterator pEnd = assembly->assemblyPrimEnd();

				for (PrimIterator it = assembly->assemblyPrimBegin(); it != pEnd; ++it)
				{
					Primitive* p = *it;

					if (p->getCoordinateFrame().translation.y < -500.0f)
						fallen.append(p);
				}
			}
		}
	}

	// PartInstance::onAncestorChanged 0059aae0, call at 0059ab3a): primitives.fastAppend (worldIndex +0x50 = size,
	// Array::append 0059a190), world +0x58 = this, then the first stage and the ContactManager.
	void World::insertPrimitive(Primitive* p)
	{
		primitives.fastAppend(p);
		p->world = this;

		static_cast<CleanStage*>(jointStage)->onPrimitiveAdded(p);
		contactManager->onPrimitiveAdded(p);
	}

	// PartInstance::onAncestorChanged 0059aae0, call at 0059ab21): destroyJoints(p, NULL) 005ea3f0,
	// ContactManager 0060cc40, first stage 0064a400, primitives.fastRemove (last element moved into p's slot,
	// resize 00599a70, worldIndex = -1), world = NULL.
	void World::removePrimitive(Primitive* p)
	{
		destroyJoints(p, NULL);

		contactManager->onPrimitiveRemoved(p);

		static_cast<CleanStage*>(jointStage)->onPrimitiveRemoving(p);

		primitives.fastRemove(p);

		p->world = NULL;
	}

	// World::insertJoint. With both ends set and distinct, an already existing joint between them (Primitive::getJoint
	// 005e7ce0) is destroyed through destroyJoint 005e9dd0; then the first stage (+0x88) onEdgeAdded (slot 4),
	// ++numJoints (+0xe4), breakableJoints.insert for a breakable joint.
	void World::insertJoint(Joint* j)
	{
		Primitive* p0 = j->getPrimitive(0);
		Primitive* p1 = j->getPrimitive(1);

		if (p0 && p1 && p0 != p1)
		{
			if (Joint* existing = Primitive::getJoint(p0, p1))
				destroyJoint(existing);
		}

		static_cast<IWorldStage*>(jointStage)->onEdgeAdded(j);
		numJoints++;
		if (j->isBreakable())
			breakableJoints.insert(j);
	}

	// 005e9b80 (`ret 8`): the assembly root primitive ([[a+0x24]+0x1c]) raised on
	// the +0x40 (AssemblyPhysicsOn) or +0x60 (AssemblyPhysicsOff) notifier base. INFERRED name; see World2008.h.
	void World::notifyAssemblyPhysics(Assembly* a, bool on)
	{
		Primitive* root = a->getRootClump()->getRootPrimitive();

		if (on)
		{
			AssemblyPhysicsOn e;
			e.primitive = root;
			Notifier<World, AssemblyPhysicsOn>::raise(e);
		}
		else
		{
			AssemblyPhysicsOff e;
			e.primitive = root;
			Notifier<World, AssemblyPhysicsOff>::raise(e);
		}
	}

}

#undef _RELEASEASSERT
#define NATIVE_WORLD_LAYOUT

namespace RBX
{
	// INFERRED: file-local copy of inline World::removeFromBreakable (World2008.h does not declare it).
	// 005ea3a0 stores the joint back into its argument slot before isBreakable, the by-value parameter of an inlined
	// helper whose address set::erase(const key&) takes.
	static inline void removeFromBreakable(std::set<Joint*>& breakableJoints, Joint* j)
	{
		if (j->isBreakable())
			breakableJoints.erase(j);
	}

	// 005ea3a0
	void World::removeJoint(Joint* j)
	{
		removeFromBreakable(breakableJoints, j);

		// INFERRED: World2008.h types jointStage as IStage* (2008: a CleanStage); the call is IWorldStage slot 5.
		static_cast<IWorldStage*>(jointStage)->onEdgeRemoving(j);

		numJoints--;
	}
}

#undef _RELEASEASSERT
#define NATIVE_WORLD_LAYOUT
#define NATIVE_CLUMP_DECL // the native 2008 RBX::Clump / RBX::Assembly (assemblyPrimBegin 005e5fa0 / End 005e5fc0)

namespace RBX
{
	// 005e9410: the primitive's assembly (005e7570), the SLEEP_STAGE (5) found by the findStage walk from the first stage
	// (+0x88), then SleepStage::onWakeUpRequest 0064b890 (assembly, flag). Nothing happens without an assembly.
	void World::ticklePrimitive(Primitive* p, bool value)
	{
		Assembly* assembly = p->getAssembly();
		if (assembly)
			static_cast<SleepStage*>(jointStage->findStage(IStage::SLEEP_STAGE))->onWakeUpRequest(assembly, value);
	}

	template<class Class>
	Class* ServiceProvider::create(const Instance* context)
	{
		while (context)
		{
			if (const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(context))
				return provider->create<Class>();
			context = context->getParent();
		}
		return NULL;
	}

	template PhysicsService* ServiceProvider::create<PhysicsService>(const Instance* context);
}

template void RBX::Name::callDoDeclare<RBX::sLocalBackpack>();

template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings, enum RBX::World::EThrottle>::EnumPropDescriptor(
    char const*, char const*, RBX::World::EThrottle (RBX::DebugSettings::*)() const,
    void (RBX::DebugSettings::*)(RBX::World::EThrottle), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings, enum RBX::World::EThrottle>::EnumPropDescriptor(
    char const*, char const*, RBX::World::EThrottle (RBX::DebugSettings::*)() const,
    void (RBX::DebugSettings::*)(RBX::World::EThrottle const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings, enum RBX::World::EThrottle>::EnumPropDescriptor(
    char const*, char const*, RBX::World::EThrottle (RBX::DebugSettings::*)(),
    void (RBX::DebugSettings::*)(RBX::World::EThrottle), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings, enum RBX::World::EThrottle>::EnumPropDescriptor(
    char const*, char const*, RBX::World::EThrottle (RBX::DebugSettings::*)(),
    void (RBX::DebugSettings::*)(RBX::World::EThrottle const&), RBX::Reflection::PropertyDescriptor::Functionality);

template class RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings, enum RBX::World::EThrottle>;

// ---- merged from WorldJointRotate.cpp ----
namespace RBX
{
	RotateJoint::RotateJoint(
	    Primitive* axlePrim, Primitive* holePrim, const G3D::CoordinateFrame& c0, const G3D::CoordinateFrame& c1)
	    : MultiJoint(axlePrim, holePrim, c0, c1, 2),
	      rotateConnector(NULL)
	{
	}

	RotateJoint::RotateJoint() : MultiJoint(2), rotateConnector(NULL) {}

	RotateJoint::~RotateJoint() {}

	void RotateJoint::removeFromKernel()
	{
		rotateConnector = NULL;
		MultiJoint::removeFromKernel();
	}

	inline float calculateIncrementRotatePJoint(float value, float currentGoal, int steps)
	{
		return (value - currentGoal) / steps;
	}

	void RotatePJoint::stepWorld()
	{
		RotateConnector* connector = rotateConnector;
		if (connector)
			connector->getKernelInput()->setGoalCalc(channelValue, calculateIncrementRotatePJoint);
	}

	void RotateVJoint::stepWorld()
	{
		RotateConnector* connector = rotateConnector;
		if (connector)
		{
			float perWorldStep = channelValue / (float)Constants::worldStepsPerUiStep();
			connector->getKernelInput()->setDelta(perWorldStep / (float)Constants::kernelStepsPerWorldStep());
		}
	}

	void DynamicRotateJoint::stepUi(int uiStepId)
	{
		channelValue = getChannelValue(uiStepId);
		if (channelValue != 0.0f)
		{
			World* world = getWorld();
			world->ticklePrimitive(getPrimitive(0), true);
			world->ticklePrimitive(getPrimitive(1), true);
		}
	}

	RotatePJoint::RotatePJoint(
	    Primitive* axlePrim, Primitive* holePrim, const G3D::CoordinateFrame& c0, const G3D::CoordinateFrame& c1)
	    : DynamicRotateJoint(axlePrim, holePrim, c0, c1)
	{
	}

	RotateVJoint::RotateVJoint(
	    Primitive* axlePrim, Primitive* holePrim, const G3D::CoordinateFrame& c0, const G3D::CoordinateFrame& c1)
	    : DynamicRotateJoint(axlePrim, holePrim, c0, c1)
	{
	}

	// unit-local pattern. INFERRED: 00645e59 `sub eax, 6` (ROTATE), 00645e65 `sub eax, 1` -> new 0xc8 with EH state 2

	RotateJoint* RotateJoint::surfaceTypeToJoint(SurfaceType surfaceType, Primitive* axlePrim, Primitive* holePrim,
	    const G3D::CoordinateFrame& c0, const G3D::CoordinateFrame& c1)
	{
		switch (surfaceType)
		{
		case ROTATE:
			return new RotateJoint(axlePrim, holePrim, c0, c1);
		case ROTATE_P:
			return new RotatePJoint(axlePrim, holePrim, c0, c1);
		case ROTATE_V:
			return new RotateVJoint(axlePrim, holePrim, c0, c1);
		default:
			return NULL;
		}
	}
}

#define NATIVE_PRIMITIVE_NATIVE_BODY

namespace RBX
{
	World::EThrottle World::environmentalThrottle = World::DefaultAuto; // 0097ac54 (.bss, 0)
	int SpatialHash::gridSize = 8;                                      // 009625ac (.data, initial 8)
	bool ContactManager::ignoreBool = false;                            // INFERRED: address unknown, zero
}

// ---- merged from WorldJoint.cpp ----
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/Math.h"

namespace RBX
{
	Joint::Joint(Primitive* prim0, Primitive* prim1, const G3D::CoordinateFrame& _jointCoord0,
	    const G3D::CoordinateFrame& _jointCoord1)
	    : Edge(prim0, prim1),
	      jointOwner(NULL),
	      active(false)
	{
		jointCoord0 = Math::snapToGrid(_jointCoord0, 0.1f);
		jointCoord1 = Math::snapToGrid(_jointCoord1, 0.1f);
	}

	Joint::Joint() : Edge(NULL, NULL), jointOwner(NULL), active(false), jointCoord0(), jointCoord1() {}

	Joint::~Joint() {}

	void Joint::setPrimitive(int i, Primitive* p)
	{
		if (p != getPrimitive(i))
		{
			World* world = getWorld();
			if (world && getPrimitive(i))
				world->onJointPrimitiveNulling(this, getPrimitive(i));
			Edge::setPrimitive(i, p);
			if (world && p)
				world->onJointPrimitiveSet(this, p);
		}
	}

	void Joint::setJointCoord(int i, const G3D::CoordinateFrame& c)
	{
		if (c != getJointCoord(i))
		{
			if (i == 0)
				jointCoord0 = c;
			else
				jointCoord1 = c;

			World* world = getWorld();
			if (world)
			{
				world->removeJoint(this);
				world->insertJoint(this);
			}
		}
	}

	bool Joint::canBuildJointLoose(Primitive* p0, Primitive* p1, NormalId nId0, NormalId nId1)
	{
		return canBuildJoint(p0, p1, nId0, nId1, 0.05f, 0.05f);
	}

	bool Joint::canBuildJointTight(Primitive* p0, Primitive* p1, NormalId nId0, NormalId nId1)
	{
		return canBuildJoint(p0, p1, nId0, nId1, 0.01f, 0.01f);
	}
}

#include "v8world/SimJobStage2008.h"
#include "v8world/ClumpStage.h"
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define RBX_PROFILING_MARK_NOINLINE
#undef _RELEASEASSERT
#include "v8world/CleanStage2008.h"
#include "v8world/SpatialHash2008.h"
#include "v8world/SimJobStage2008.h"
#include "v8world/ClumpStage.h"

namespace RBX
{
	Kernel& World::getKernel()
	{
		return *jointStage->getKernel();
	}

	int World::getMetric(IWorldStage::MetricType metricType) const
	{
		return jointStage->getMetric(metricType);
	}

	void World::onPrimitiveContactParametersChanged(Primitive* p)
	{
		for (Contact* curContact = p->getFirstContact(); curContact != NULL; curContact = p->getNextContact(curContact))
		{
			curContact->onPrimitiveContactParametersChanged();
		}
	}

	void World::onPrimitiveExtentsChanged(Primitive* p)
	{
		contactManager->onPrimitiveExtentsChanged(p);
	}

	void World::onPrimitiveGeometryTypeChanged(Primitive* p)
	{
		contactManager->onPrimitiveGeometryTypeChanged(p);
	}

	void World::onPrimitiveTouched(Primitive* touchP, Primitive* touchOtherP)
	{
		touch.append(touchP);
		touchOther.append(touchOtherP);
	}

	// 005e9170: mov eax, [ecx+0x84] (contactManager); mov ecx, [eax] (spatialHash); mov eax, [ecx+0x78]; ret.
	// World.cpp order.
	int World::getNumHashNodes() const
	{
		return contactManager->getSpatialHash().getNodesOut();
	}

	// 005e9180: same shape, [spatialHash+0x7c].
	int World::getMaxBucketSize() const
	{
		return contactManager->getSpatialHash().getMaxBucket();
	}

	// the 2008 Assembly of v8world/AssemblyLayout.h (assemblyPrimBegin 005e5fa0 / assemblyPrimEnd 005e5fc0), which this

	void World::createJoints(Primitive* p)
	{
		createJoints(p, NULL);
	}

	void World::destroyJoints(Primitive* p)
	{
		destroyJoints(p, NULL);
	}

	void World::createJointsToWorld(const G3D::Array<Primitive*>& primitives)
	{
		std::set<Primitive*> ignore;
		for (int i = 0; i < primitives.size(); i++)
			ignore.insert(primitives[i]);

		for (int i = 0; i < primitives.size(); i++)
			createJoints(primitives[i], &ignore);
	}

	void World::destroyJointsToWorld(const G3D::Array<Primitive*>& primitives)
	{
		std::set<Primitive*> ignore;
		for (int i = 0; i < primitives.size(); i++)
			ignore.insert(primitives[i]);

		for (int i = 0; i < primitives.size(); i++)
			destroyJoints(primitives[i], &ignore);
	}

	template void Notifier<World, AutoJoin>::raise(AutoJoin) const;
	template void Notifier<World, AutoDestroy>::raise(AutoDestroy) const;
	template void Notifier<World, AssemblyPhysicsOn>::raise(AssemblyPhysicsOn) const;
	template void Notifier<World, AssemblyPhysicsOff>::raise(AssemblyPhysicsOff) const;
}

// World +0x88 is a CleanStage under the kernel-stages opt-in (first native-flags include; 2008 StageType numbering).
namespace RBX
{
	// 005e9240: mov ecx, [ecx+0x88]; jmp CleanStage::onJointPrimitiveNulling 0064a420
	#pragma auto_inline(off)
void World::onJointPrimitiveNulling(Joint* j, Primitive* p)
	{
		jointStage->onJointPrimitiveNulling(j, p);
	}

	// 005e9250: tail call of CleanStage::onJointPrimitiveSet 0064a460
	void World::onJointPrimitiveSet(Joint* j, Primitive* p)
	{
		jointStage->onJointPrimitiveSet(j, p);
	}

	// vtable +0x10), then numContacts (+0xe8) is incremented. Callers ContactManager::onNewPair 0060d8c8 / getHit.
	#pragma auto_inline(on)
void World::insertContact(Contact* c)
	{
		jointStage->onEdgeAdded(c);
		numContacts++;
	}

	// of the contact, then --numContacts. Caller ContactManager::onPrimitiveGeometryTypeChanged 0060d995.
	void World::destroyContact(Contact* c)
	{
		jointStage->onEdgeRemoving(c);
		delete c;
		numContacts--;
	}

	// 005e93b0: IStage::findStage walk (getStageType slot 1) for SIMJOB_STAGE 6
	SimJobStage& World::getSimJobStage()
	{
		return *rbx_static_cast<SimJobStage*>(jointStage->findStage(IStage::SIMJOB_STAGE));
	}

	// 005e93e0: IStage::findStage walk for SLEEP_STAGE 5
	SleepStage* World::getSleepStage()
	{
		return rbx_static_cast<SleepStage*>(jointStage->findStage(IStage::SLEEP_STAGE));
	}

	void World::onPrimitiveCanCollideChanged(Primitive* p)
	{
		rbx_static_cast<ClumpStage*>(jointStage->findStage(IStage::CLUMP_STAGE))->onPrimitiveCanSleepChanged(p);
	}

	// 005e94a0: findStage(CLUMP_STAGE 2) walk, then ClumpStage::onPrimitiveAddedAnchor 0064cc40
	void World::onPrimitiveAddedAnchor(Primitive* p)
	{
		rbx_static_cast<ClumpStage*>(jointStage->findStage(IStage::CLUMP_STAGE))->onPrimitiveAddedAnchor(p);
	}

	// 005e94e0: findStage(CLUMP_STAGE 2) walk, then ClumpStage 0064ccf0 (anchor removal)
	void World::onPrimitiveRemovingAnchor(Primitive* p)
	{
		rbx_static_cast<ClumpStage*>(jointStage->findStage(IStage::CLUMP_STAGE))->onPrimitiveRemovingAnchor(p);
	}

	// 005e9520: findStage(CLUMP_STAGE 2) walk, then tail call of ClumpStage 0064cad0 (no argument: process)
	void World::update()
	{
		rbx_static_cast<ClumpStage*>(jointStage->findStage(IStage::CLUMP_STAGE))->process();
	}

	// 005e9dd0 (`ret 4`, only caller World::insertJoint 005ea320 at 005ea34e, after
	// Primitive::getJoint(p0, p1) 005e7ce0 found an existing joint): the private World::destroyJoint(Joint*) that the
	// engine-world World.h declares (no body elsewhere). Sets inJointNotification (+0xa5), raises AutoDestroy through
	void World::destroyJoint(Joint* j)
	{
		inJointNotification = true;
		Notifier<World, AutoDestroy>::raise(AutoDestroy(j));
		inJointNotification = false;
	}
}

#undef _RELEASEASSERT

namespace RBX
{
	// 005e9fd0
	float World::step(float desiredInterval, unsigned int unused, bool moveBodiesTest)
	{
		inStepCode = true;
		Profiling::Mark mark(*profilingWorldStep, true);
		double startTick = G3D::System::getTick();
		int steps = G3D::max(1, G3D::iRound(floorf(desiredInterval * Constants::worldStepsPerSec())));
		int uiStep = worldStepId / Constants::worldStepsPerUiStep();
		{
			Profiling::Mark markAssembly(*profilingAssemblyStep, false);
			rbx_static_cast<ClumpStage*>(jointStage->findStage(IStage::CLUMP_STAGE))->process();
		}
		{
			Profiling::Mark markUi(*profilingUiStep, false);
			inStepCode = false;
			doBreakJoints();
			inStepCode = true;
			touch.fastClear();
			touchOther.fastClear();
			rbx_static_cast<ClumpStage*>(jointStage->findStage(IStage::CLUMP_STAGE))->stepUi(uiStep);
			getSimJobStage().notifyMovingPrimitives();
		}
		{
			Profiling::Mark markPreStep(*profilingPreStep, false);
			sub_005e9550(unused);
		}
		bool throttling = false;
		int unthrottled = 0;
		for (int i = 0; i < steps; ++i)
		{
			{
				Profiling::Mark markInner(*profilingPreStepInner, false);
				sub_005e9bb0();
			}
			{
				Profiling::Mark markBroadphase(*profilingBroadphase, false);
				if (!moveBodiesTest)
					contactManager->stepWorld(unknownB8);
			}
			jointStage->stepWorld(worldStepId, uiStep, throttling, moveBodiesTest);
			unthrottled += !throttling;
			switch (environmentalThrottle)
			{
			case DefaultAuto: {
				double elapsed = G3D::System::getTick() - startTick;
				throttling = elapsed > (i + 1) * Constants::worldDt();
				break;
			}
			case Random:
				throttling = i % 2 == 0;
				break;
			case Always:
				throttling = true;
				break;
			default:
				throttling = false;
			}
			++worldStepId;
		}
		inStepCode = false;
		throttlePercentage = (float)unthrottled / (float)steps;
		return Constants::worldDt() * steps;
	}

	void World::joinAll()
	{
		for (int i = 0; i < primitives.size(); i++)
			createJoints(primitives[i],
			    NULL); // = createJoints(Primitive*) inlined (it is a tail call into the two-argument overload)
	}
}

#undef _RELEASEASSERT

namespace RBX
{
	World::World()
	    : throttlePercentage(100.0f),
	      contactManager(new ContactManager(this)),
	      jointStage(new CleanStage(
	          NULL, this)), // 005ea920: first 2008 stage is a CleanStage 0064a310 (new 0x10); it news the JointStage
	      inStepCode(false),
	      inJointNotification(false),
	      worldStepId(0),
	      numJoints(0),
	      numContacts(0),
	      numLinkCalls(0),
	      profilingWorldStep(new Profiling::CodeProfiler("World Step")),
	      profilingPreStep(new Profiling::CodeProfiler("Pre Step")),
	      profilingAssemblyStep(new Profiling::CodeProfiler("Assembly Step")),
	      profilingUiStep(new Profiling::CodeProfiler("UI Step")),
	      profilingPreStepInner(new Profiling::CodeProfiler("Pre Step 8 Inner")),
	      profilingBroadphase(new Profiling::CodeProfiler("Broadphase"))
	{
		profilingAssemblyStep->parent = profilingWorldStep.get();
		profilingUiStep->parent = profilingWorldStep.get();
		profilingPreStep->parent = profilingWorldStep.get();
		profilingPreStepInner->parent = profilingWorldStep.get();
		profilingBroadphase->parent = profilingWorldStep.get();
	}

	World::~World()
	{
		RBXASSERT(numJoints == 0);
		RBXASSERT(numContacts == 0);
		RBXASSERT(primitives.size() == 0);
		RBXASSERT(breakableJoints.size() == 0);

		delete jointStage;
		delete contactManager;
	}

}