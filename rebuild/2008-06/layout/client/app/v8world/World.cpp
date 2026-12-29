// World.cpp
// Physics world: owns primitives, joints and contacts and steps the simulation.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define RBX_PROFILING_MARK_NOINLINE
#undef _RELEASEASSERT
#include "v8world/JointBuilder.h"
#include "v8world/Joint.h"
#include "v8world/Primitive.h"
#include "v8world/World.h"
#include "v8world/ContactManager.h"
#include "v8world/SleepStage.h"
#include "v8datamodel/LocalBackpack.h"
#include "v8datamodel/DebugSettings.h"
#include "v8kernel/Connector.h"
#include "v8kernel/Kernel.h"
#include "v8world/SpatialHash.h"
#include "v8world/SimJobStage.h"

namespace RBX
{
	static bool inIgnoreGroup(std::set<Primitive*>* ignoreGroup, Primitive* p)
	{
		return ignoreGroup != NULL && ignoreGroup->find(p) != ignoreGroup->end();
	}

	// Creates any possible joints between the part and touching parts outside the ignored group.
	void World::createJoints(Primitive* p, std::set<Primitive*>* ignoreGroup)
	{
		numLinkCalls++;
		tempPrimitives.fastClear();
		contactManager->getPrimitivesTouchingExtents(p->getFastFuzzyExtents(), p, tempPrimitives);

		for (int i = 0; i < tempPrimitives.length(); i++)
		{
			Primitive* currentPrim = tempPrimitives[i];

			if (!inIgnoreGroup(ignoreGroup, currentPrim))
			{
				if (!Primitive::getJoint(p, currentPrim))
				{
					Joint* canJoin = JointBuilder::canJoin(p, currentPrim);
					if (canJoin)
					{
						insertJoint(canJoin);
						inJointNotification = true;
						Notifier<World, AutoJoin>::raise(AutoJoin(canJoin));
						inJointNotification = false;
					}
				}
			}
		}
	}

	// Destroys every non-free, non-anchor joint of the part except those into the ignored group.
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
					inJointNotification = true;
					Notifier<World, AutoDestroy>::raise(AutoDestroy(j));
					inJointNotification = false;
				}
			}
		}
	}

	void World::onAssemblyExtentsChanged(Assembly* a)
	{
		PrimIterator end = a->assemblyPrimEnd();

		for (PrimIterator it = a->assemblyPrimBegin(); it != end; ++it)
		{
			contactManager->onPrimitiveExtentsChanged(*it);
		}
	}

	void World::doBreakJoints()
	{
		std::set<Joint*>::iterator it = breakableJoints.begin();

		while (it != breakableJoints.end())
		{
			Joint* joint = *it;
			++it;

			if (joint->inKernel() && joint->isBroken())
			{
				inJointNotification = true;
				Notifier<World, AutoDestroy>::raise(AutoDestroy(joint));
				inJointNotification = false;
			}
		}
	}

	// INFERRED: file-local helper (no code of its own): the 2008 moving test of an assembly (SleepInfo +0x18 behind a NULL test, states AWAKE / RECURSIVE_WAKE_PENDING / WAKE_PENDING in that order, as the SleepStage isMoving inline).
	static inline bool assemblyIsMoving(Assembly* a)
	{
		int state = AssemblyLayout::getSleepStatus(a);
		return state == Sim::AWAKE || state == Sim::RECURSIVE_WAKE_PENDING || state == Sim::WAKE_PENDING;
	}

	void World::preStep(int unused)
	{
		for (int i = 0; i < primitives.size(); i++)
		{
			Primitive* p = primitives[i];
			Assembly* a = p->getAssembly();
			bool moving = assemblyIsMoving(a);

			if (moving && p != a->getRootClump()->getRootPrimitive())
				continue;

			p->getCoordinateFrame();

			if (!moving)
				p->getFastFuzzyExtents();
		}
	}

	void World::preStepInner()
	{
		movingPrimitives.resize(0);

		for (int i = 0; i < primitives.size(); i++)
		{
			Primitive* p = primitives[i];
			Assembly* a = p->getAssembly();
			if (assemblyIsMoving(a))
			{
				movingPrimitives.append(p);

				if (p != a->getRootClump()->getRootPrimitive())
					p->getCoordinateFrame();

				p->getFastFuzzyExtents();
			}
		}
	}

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

	void World::insertPrimitive(Primitive* p)
	{
		primitives.fastAppend(p);
		p->world = this;

		static_cast<CleanStage*>(jointStage)->onPrimitiveAdded(p);
		contactManager->onPrimitiveAdded(p);
	}

	void World::removePrimitive(Primitive* p)
	{
		destroyJoints(p, NULL);

		contactManager->onPrimitiveRemoved(p);

		static_cast<CleanStage*>(jointStage)->onPrimitiveRemoving(p);

		primitives.fastRemove(p);

		p->world = NULL;
	}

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

	// INFERRED name; see World2008.h.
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

	void World::removeFromBreakable(Joint* j)
	{
		if (j->isBreakable())
			breakableJoints.erase(j);
	}

	// Removes a joint from the breakable list and joint stage.
	void World::removeJoint(Joint* j)
	{
		removeFromBreakable(j);

		// INFERRED: World2008.h types jointStage as IStage* (2008: a CleanStage); the call is IWorldStage slot 5.
		static_cast<IWorldStage*>(jointStage)->onEdgeRemoving(j);

		numJoints--;
	}

	void World::ticklePrimitive(Primitive* p, bool value)
	{
		Assembly* assembly = p->getAssembly();
		if (assembly)
			static_cast<SleepStage*>(jointStage->findStage(IStage::SLEEP_STAGE))->onWakeUpRequest(assembly, value);
	}

	World::EThrottle World::environmentalThrottle = World::DefaultAuto; // 0097ac54 (.bss, 0)
	int SpatialHash::gridSize = 8;                                      // 009625ac (.data, initial 8)
	bool ContactManager::ignoreBool = false;                            // INFERRED: address unknown, zero
}

#include "v8world/ClumpStage.h"

namespace RBX
{
	Kernel& World::getKernel()
	{
		return *jointStage->getKernel();
	}

	const Kernel& World::getKernel() const
	{
		return *jointStage->getKernel();
	}

	int World::getMetric(IWorldStage::MetricType metricType) const
	{
		return jointStage->getMetric(metricType);
	}

	// Tells every contact on the primitive that its parameters changed.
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

	// Number of spatial hash nodes in use.
	int World::getNumHashNodes() const
	{
		return contactManager->getSpatialHash().getNodesOut();
	}

	// Longest spatial hash bucket seen.
	int World::getMaxBucketSize() const
	{
		return contactManager->getSpatialHash().getMaxBucket();
	}

	void World::createJoints(Primitive* p)
	{
		createJoints(p, NULL);
	}

	void World::destroyJoints(Primitive* p)
	{
		destroyJoints(p, NULL);
	}

	// Creates joints between these primitives and the rest of the world.
	void World::createJointsToWorld(const G3D::Array<Primitive*>& primitives)
	{
		std::set<Primitive*> ignore;
		for (int i = 0; i < primitives.size(); i++)
			ignore.insert(primitives[i]);

		for (int i = 0; i < primitives.size(); i++)
			createJoints(primitives[i], &ignore);
	}

	// Destroys joints between these primitives and the rest of the world.
	void World::destroyJointsToWorld(const G3D::Array<Primitive*>& primitives)
	{
		std::set<Primitive*> ignore;
		for (int i = 0; i < primitives.size(); i++)
			ignore.insert(primitives[i]);

		for (int i = 0; i < primitives.size(); i++)
			destroyJoints(primitives[i], &ignore);
	}

	// Forwards joint endpoint changes to the first stage.
	void World::onJointPrimitiveNulling(Joint* j, Primitive* p)
	{
		jointStage->onJointPrimitiveNulling(j, p);
	}

	void World::onJointPrimitiveSet(Joint* j, Primitive* p)
	{
		jointStage->onJointPrimitiveSet(j, p);
	}

	void World::insertContact(Contact* c)
	{
		jointStage->onEdgeAdded(c);
		numContacts++;
	}

	void World::destroyContact(Contact* c)
	{
		jointStage->onEdgeRemoving(c);
		delete c;
		numContacts--;
	}

	// Finds the sim job stage.
	SimJobStage& World::getSimJobStage()
	{
		return *rbx_static_cast<SimJobStage*>(jointStage->findStage(IStage::SIMJOB_STAGE));
	}

	// Finds the sleep stage.
	SleepStage* World::getSleepStage()
	{
		return rbx_static_cast<SleepStage*>(jointStage->findStage(IStage::SLEEP_STAGE));
	}

	const SleepStage* World::getSleepStage() const
	{
		return rbx_static_cast<SleepStage*>(jointStage->findStage(IStage::SLEEP_STAGE));
	}

	void World::onPrimitiveCanCollideChanged(Primitive* p)
	{
		rbx_static_cast<ClumpStage*>(jointStage->findStage(IStage::CLUMP_STAGE))->onPrimitiveCanSleepChanged(p);
	}

	void World::onPrimitiveAddedAnchor(Primitive* p)
	{
		rbx_static_cast<ClumpStage*>(jointStage->findStage(IStage::CLUMP_STAGE))->onPrimitiveAddedAnchor(p);
	}

	void World::onPrimitiveRemovingAnchor(Primitive* p)
	{
		rbx_static_cast<ClumpStage*>(jointStage->findStage(IStage::CLUMP_STAGE))->onPrimitiveRemovedAnchor(p);
	}

	void World::update()
	{
		rbx_static_cast<ClumpStage*>(jointStage->findStage(IStage::CLUMP_STAGE))->process();
	}

	void World::destroyJoint(Joint* j)
	{
		inJointNotification = true;
		Notifier<World, AutoDestroy>::raise(AutoDestroy(j));
		inJointNotification = false;
	}

	// Advances the physics simulation by the number of fixed steps covering the interval.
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
			preStep(unused);
		}
		bool throttling = false;
		int unthrottled = 0;
		for (int i = 0; i < steps; ++i)
		{
			{
				Profiling::Mark markInner(*profilingPreStepInner, false);
				preStepInner();
			}
			{
				Profiling::Mark markBroadphase(*profilingBroadphase, false);
				if (!moveBodiesTest)
					contactManager->stepWorld(movingPrimitives);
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

	// Creates joints for every primitive in the world.
	void World::joinAll()
	{
		for (int i = 0; i < primitives.size(); i++)
			// Same as createJoints(Primitive*).
			createJoints(primitives[i], NULL);
	}

	// Builds the stage pipeline and contact manager and parents the profilers.
	World::World()
	    : throttlePercentage(100.0f),
	      contactManager(new ContactManager(this)),
	      jointStage(new CleanStage(
	          NULL, this)), // first 2008 stage is a CleanStage 0064a310 (new 0x10); it news the JointStage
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
		getSleepStage()->profilingCollision->parent = profilingWorldStep.get();
		getSleepStage()->profilingWake->parent = profilingWorldStep.get();
		getSleepStage()->profilingSleep->parent = profilingWorldStep.get();
		getKernel().profilingKernel->parent = profilingWorldStep.get();
	}

	// Asserts the world is empty, then frees the pipeline and contact manager.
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

#include "v8world/Edge.h"

namespace RBX
{
	void IWorldStage::onEdgeAdded(Edge* e)
	{
		e->putInPipeline(this);
		getDownstreamWS()->onEdgeAdded(e);
	}

	void IWorldStage::onEdgeRemoving(Edge* e)
	{
		getDownstreamWS()->onEdgeRemoving(e);
		e->removeFromStage(this);
	}

	int IWorldStage::getMetric(MetricType metricType)
	{
		return getDownstreamWS()->getMetric(metricType);
	}
}

#include "v8world/JointStage.h"
#include "util/RunningAverage.h"
#include "util/Math.h"
#include <intrin.h>

namespace RBX
{
	JointStage::JointStage(IStage* upstream, World* world) : IWorldStage(upstream, new ClumpStage(this, world), world)
	{
	}

	IStage::StageType JointStage::getStageType()
	{
		return JOINT_STAGE;
	}

	JointStage::~JointStage() {}

	// Reports whether both ends of an edge have passed this stage.
	bool JointStage::edgeHasPrimitivesDownstream(Edge* e)
	{
		Primitive* p0 = e->getPrimitive(0);
		Primitive* p1 = e->getPrimitive(1);
		if (p0->inPipeline() && p1->inPipeline() && p0->downstreamOfStage(this) && p1->downstreamOfStage(this))
			return true;
		return false;
	}

	// Records a joint as incomplete and indexes it by each primitive it connects.
	// INFERRED: 00668850 calls insertToListAndMap 00668340 out of line
	__declspec(noinline) void JointStage::insertToListAndMap(Edge* e)
	{
		Joint* j = rbx_static_cast<Joint*>(e);
		incompleteJoints.insert(j);
		if (Primitive* p0 = j->getPrimitive(0))
			jointMap.insert(std::make_pair(p0, j));
		if (Primitive* p1 = j->getPrimitive(1))
			jointMap.insert(std::make_pair(p1, j));
	}

	// Removes one part-to-joint entry from the lookup map.
	void JointStage::removeFromMap(Joint* j, Primitive* p)
	{
		do
		{
			if (p == NULL)
				break;
			JointMap::iterator pos;
			for (pos = jointMap.lower_bound(p); pos != jointMap.upper_bound(p); ++pos)
			{
				if (pos->second == j)
				{
					jointMap.erase(pos);
					return;
				}
			}
		} while (0);
	}

	// The part's current stage, read from memory again.
	// INFERRED: the cast and the barrier stand for edgeHasPrimitivesDownstream inlined into onPrimitiveAdded 006685b0, which reads
	// this stage's type before the first part's; the plain call compiles to the other order.
	static IStage* rereadStage(IPipelined* p)
	{
		_ReadWriteBarrier();
		return *reinterpret_cast<IStage**>(reinterpret_cast<char*>(p) + 4);
	}

	static bool isDownstream(IStage* current, JointStage* stage)
	{
		return (int)current->getStageType() > (int)stage->getStageType();
	}

	// Returns true if both ends of an edge are ready further down the pipeline.
	static bool bothEndsDownstream(JointStage* stage, Edge* e)
	{
		Primitive* prim0 = e->getPrimitive(0);
		Primitive* prim1 = e->getPrimitive(1);
		return prim0->inPipeline() && prim1->inPipeline() && isDownstream(rereadStage(prim0), stage) &&
		       prim1->downstreamOfStage(stage);
	}

	// Adds a primitive and passes on any joints whose other end is ready.
	void JointStage::onPrimitiveAdded(Primitive* p)
	{
		p->putInPipeline(this);

		static_cast<ClumpStage*>(getDownstream())->onPrimitiveAdded(p);

		std::vector<Joint*> jointsToPush;

		JointMap::iterator pos;

		for (pos = jointMap.Base::lower_bound(p); pos != jointMap.upper_bound(p); ++pos)
		{
			if (bothEndsDownstream(this, pos->second))
			{
				jointsToPush.push_back(pos->second);
			}
		}

		for (unsigned int i = 0; i < jointsToPush.size(); ++i)
		{
			Joint* j = jointsToPush[i];

			incompleteJoints.erase(j);
			removeFromMap(j, j->getPrimitive(0));
			removeFromMap(j, j->getPrimitive(1));

			getDownstreamWS()->onEdgeAdded(j);
		}
	}

	// Passes a ready edge downstream, otherwise stores it as incomplete.
	void JointStage::onEdgeAdded(Edge* e)
	{
		e->putInStage(this);
		if (edgeHasPrimitivesDownstream(e))
			getDownstreamWS()->onEdgeAdded(e);
		else
			insertToListAndMap(e);
	}

	// Removes an edge from downstream or from the waiting lists.
	void JointStage::onEdgeRemoving(Edge* e)
	{
		if (e->downstreamOfStage(this))
		{
			getDownstreamWS()->onEdgeRemoving(e);
		}
		else
		{
			Joint* j = rbx_static_cast<Joint*>(e);
			incompleteJoints.erase(j);
			removeFromMap(j, j->getPrimitive(0));
			removeFromMap(j, j->getPrimitive(1));
		}
		e->removeFromStage(this);
	}

	// Pulls a part's joints back into this stage before the part leaves.
	void JointStage::onPrimitiveRemoving(Primitive* p)
	{
		std::vector<Joint*> moveJoints;

		for (Joint* j = p->getFirstJoint(); j; j = p->getNextJoint(j))
		{
			if (j->getJointType() != Joint::ANCHOR_JOINT && j->getJointType() != Joint::FREE_JOINT &&
			    j->downstreamOfStage(this))
				moveJoints.push_back(j);
		}

		for (size_t i = 0; i < moveJoints.size(); ++i)
		{
			Joint* j = moveJoints[i];
			getDownstreamWS()->onEdgeRemoving(j);
			insertToListAndMap(j);
		}

		rbx_static_cast<ClumpStage*>(getDownstream())->onPrimitiveRemoving(p);
		p->removeFromStage(this);
	}

	void RunningAverageState::update(const G3D::CoordinateFrame& cofm, float radius)
	{
		float weightNew = 1.0f - 0.75f;
		position = 0.75f * position + weightNew * cofm.translation;
		angles = (angles * 0.75f) + (Quaternion(cofm.rotation) * (weightNew * radius));
	}

	// Reports whether a body has stayed within tolerance of its average pose.
	bool RunningAverageState::withinTolerance(const G3D::CoordinateFrame& cofm, float radius, float tolerance)
	{
		G3D::Vector3 deltaPos = Math::vector3Abs(position - cofm.translation);
		if (Math::maxAxisLength(deltaPos) > tolerance)
			return false;
		Quaternion deltaAngles = Quaternion(cofm.rotation) * radius;
		if ((angles - deltaAngles).maxComponent() > tolerance)
			return false;
		return true;
	}

	// Compares the parts' facing surfaces and returns a suitable new joint, or null.
	Joint* JointBuilder::canJoin(Primitive* p0, Primitive* p1)
	{
		const Extents& extents0 = p0->getFastFuzzyExtents();
		const Extents& extents1 = p1->getFastFuzzyExtents();

		if (extents0.separatedByMoreThan(extents1, 0.05f))
		{
			return NULL;
		}

		const G3D::CoordinateFrame& c0 = p0->getCoordinateFrame();
		const G3D::CoordinateFrame& c1 = p1->getCoordinateFrame();

		for (int i = 0; i < 6; i++)
		{
			int axis = i % 3;
			G3D::Vector3 faceNormal;
			faceNormal.x = c0.rotation[0][axis];
			faceNormal.y = c0.rotation[1][axis];
			faceNormal.z = c0.rotation[2][axis];
			faceNormal *= ((i / 3) * -2 + 1);

			NormalId nId1 = Math::getClosestObjectNormalId(-faceNormal, c1.rotation);
			Joint* joint = RotateJoint::canBuildJoint(p0, p1, (NormalId)i, nId1);

			if (joint)
				return joint;

			joint = WeldJoint::canBuildJoint(p0, p1, (NormalId)i, nId1);

			if (joint)
				return joint;

			joint = SnapJoint::canBuildJoint(p0, p1, (NormalId)i, nId1);

			if (joint)
				return joint;

			joint = GlueJoint::canBuildJoint(p0, p1, (NormalId)i, nId1);

			if (joint)
				return joint;
		}
		return NULL;
	}
}
