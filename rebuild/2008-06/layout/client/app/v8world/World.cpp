// World.cpp
// Physics world: owns primitives, joints and contacts and steps the simulation.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
namespace RBX
{
	class Joint;
	class Primitive;

	// v8world/JointBuilder.h without its includes: that header brings in the 2007 Primitive.h and Joint.h, which cannot be
	// combined with Primitive2008.h and Joints2008.h.
	class JointBuilder
	{
	public:
		static Joint* canJoin(Primitive* p0, Primitive* p1);
	};
}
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

#include "v8world/ClumpStage.h"
#include "v8world/Edge.h"
#include "v8world/JointStage.h"
#include "util/RunningAverage.h"
#include "util/Math.h"
#include <intrin.h>
#include "v8world/Ball.h"
#include "v8world/Block.h"
#include "v8world/Contact.h"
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

	// True if this pair already covers the same bodies and features.
	inline bool GeoPair::match(Body* _b0, Body* _b1, GeoPairType _pairType, int id0, int id1)
	{
		if (_pairType == POINT_PLANE_PAIR)
		{
			return _b0 == body0 && _b1 == body1 && id0 == pairData.point0ID && id1 == pairData.normalID1;
		}
		else if (_pairType == EDGE_EDGE_PLANE_PAIR)
		{
			return _b0 == body0 && _b1 == body1 && id0 == pairData.normalID0 && id1 == pairData.normalID1;
		}
		else
		{
			return (_b0 == body0 && _b1 == body1 && id0 == pairData.normalID0 && id1 == pairData.normalID1) ||
			       (_b0 == body1 && _b1 == body0 && id0 == pairData.normalID1 && id1 == pairData.normalID0);
		}
	}
	static const IStage::StageType kernelStageType = static_cast<IStage::StageType>(7);

	// their own).
	inline Ball* BallBlockContact::ball()
	{
		return static_cast<Ball*>(ballPrim()->getGeometry());
	}

	inline Block* BallBlockContact::block()
	{
		return static_cast<Block*>(blockPrim()->getGeometry());
	}

	inline Block* BlockBlockContact::block(int i)
	{
		return static_cast<Block*>(getPrimitive(i)->getGeometry());
	}

	// Separating-axis search for the best touching face or edge pair between two blocks.
	bool BlockBlockContact::getBestPlaneEdge(float overlapIgnored)
	{
		float bestPlaneLength = Math::inf();
		float bestEdgeLength = Math::inf();
		float lastPlaneLength = Math::inf();
		int lastFeature[2] = {feature[0], feature[1]};
		bool checkLastFeature =
		    (lastFeature[0] >= 0 && lastFeature[0] < 6) || (lastFeature[1] >= 0 && lastFeature[1] < 6);

		for (int i = cachedBody; i < cachedBody + 2; i++)
		{
			int baseId = i % 2;
			int testId = (i + 1) % 2;

			Body* bBase = getPrimitive(baseId)->getBody();
			Body* bTest = getPrimitive(testId)->getBody();
			const G3D::CoordinateFrame& primPV0 = bBase->getPVUnsafe().position;
			const G3D::CoordinateFrame& primPV1 = bTest->getPVUnsafe().position;
			const G3D::Vector3& eBase = block(baseId)->getExtent();
			const G3D::Vector3& eTest = block(testId)->getExtent();

			G3D::Vector3 rotTransMul = primPV0.pointToObjectSpace(primPV1.translation);

			for (int j = cachedAxis; j < cachedAxis + 3; j++)
			{
				int axisId = j % 3;

				float what = Math::taxiCabMagnitude(primPV0.rotation.getColumn(axisId) * primPV1.rotation * eTest) +
				             eBase[axisId] - fabs(rotTransMul[axisId]);

				if (what > overlapIgnored)
				{
					if (checkLastFeature && lastFeature[baseId] % 3 == axisId)
						lastPlaneLength = what;

					if (what < bestPlaneLength)
					{
						bestPlaneLength = what;
						feature[baseId] = rotTransMul[axisId] > 0.0f ? axisId : axisId + 3;
						feature[testId] = -1;
						cachedBody = baseId;
						cachedAxis = axisId;
						planeContact = true;
					}
				}
				else
				{
					cachedBody = baseId;
					cachedAxis = axisId;
					Contact::contactFeatureMatches++;
					return false;
				}
			}
		}
		Contact::contactFeatureMisses++;

		if (checkLastFeature)
		{
			if (feature[0] != lastFeature[0] || feature[1] != lastFeature[1])
			{
				if (!(bestPlaneLength * 1.01f < lastPlaneLength))
				{
					bestPlaneLength = lastPlaneLength;
					feature[0] = lastFeature[0];
					feature[1] = lastFeature[1];
				}
			}
		}

		const G3D::CoordinateFrame& primPV0 = getPrimitive(0)->getBody()->getPVUnsafe().position;
		const G3D::CoordinateFrame& primPV1 = getPrimitive(1)->getBody()->getPVUnsafe().position;
		const G3D::Vector3& e0 = block(0)->getExtent();
		const G3D::Vector3& e1 = block(1)->getExtent();

		G3D::Vector3 p0p1 = primPV1.translation - primPV0.translation;

		for (int i = 0; i < 3; i++)
		{
			for (int j = 0; j < 3; j++)
			{
				G3D::Vector3 crossAxis = primPV0.rotation.getColumn(i).cross(primPV1.rotation.getColumn(j));
				if (crossAxis.unitize() <= 0.001f)
					return planeContact;

				float p0p1inCrossAxis = crossAxis.dot(p0p1);

				G3D::Vector3 crossAxisMulPV0rot = crossAxis * primPV0.rotation;
				G3D::Vector3 crossAxisMulPV1rot = crossAxis * primPV1.rotation;

				float what = Math::taxiCabMagnitude(crossAxisMulPV1rot * e1) +
				             Math::taxiCabMagnitude(crossAxisMulPV0rot * e0) - fabs(p0p1inCrossAxis);
				if (what > overlapIgnored)
				{
					if (what < bestEdgeLength)
					{
						bestEdgeLength = what;

						if (what * 10.0f < bestPlaneLength)
						{
							if (p0p1inCrossAxis > 0.0f)
							{
								feature[0] = block(0)->getClosestEdge(primPV0.rotation, (NormalId)i, crossAxis) + 6;
								feature[1] = block(1)->getClosestEdge(primPV1.rotation, (NormalId)j, -crossAxis) + 6;
							}
							else
							{
								feature[0] = block(0)->getClosestEdge(primPV0.rotation, (NormalId)i, -crossAxis) + 6;
								feature[1] = block(1)->getClosestEdge(primPV1.rotation, (NormalId)j, crossAxis) + 6;
							}
							planeContact = false;
						}
					}
				}
				else
				{
					return false;
				}
			}
		}
		return true;
	}

	bool BlockBlockContact::computeIsColliding(float overlapIgnored)
	{
		return Primitive::aaBoxCollide(*getPrimitive(0), *getPrimitive(1)) && getBestPlaneEdge(overlapIgnored);
	}

	// Reuses an existing unmatched connector for the same feature pair, or creates one.
	ContactConnector* BlockBlockContact::matchContactConnector(
	    Body* b0, Body* b1, GeoPairType _pairType, int id0, int id1)
	{
		for (int i = 0; i < matched.size(); i++)
		{
			if (!matched[i])
			{
				if (connectors[i]->match(b0, b1, _pairType, id0, id1))
				{
					matched[i] = true;
					Contact::contactPairMatches++;
					connectors[i]->setBody(0, b0);
					connectors[i]->setBody(1, b1);
					return connectors[i];
				}
			}
		}

		Contact::contactPairMisses++;
		ContactConnector* connector = createConnector(b0, b1);
		connectors.append(connector);
		matched.append(true);
		return connector;
	}

	// Sets up a connector for two crossing edges resolved along the contact face.
	void BlockBlockContact::loadGeoPairEdgeEdgePlane(int edgeBody, int planeBody, int edge0, int edge1)
	{
		NormalId edgeNormal0 = block(edgeBody)->getEdgeNormal(edge0);
		NormalId edgeNormal1 = block(planeBody)->getEdgeNormal(edge1);

		ContactConnector* matched = matchContactConnector(getPrimitive(edgeBody)->getBody(),
		    getPrimitive(planeBody)->getBody(), EDGE_EDGE_PLANE_PAIR, edgeNormal0, edgeNormal1);

		matched->setEdgeEdgePlane(block(edgeBody)->getEdgeVertex(edge0),
		    static_cast<Block*>((&prim0)[planeBody]->geometry)->getEdgeVertex(edge1), edgeNormal0, edgeNormal1, planeID,
		    block(edgeBody)->getGridSize()[edgeNormal0 % 3]);
	}

	// Clips a projected quad against a face rectangle and lists the overlap points.
	int BlockBlockContact::intersectRectQuad(G3D::Vector2& planeRect, G3D::Vector2 (&otherQuad)[4])
	{
		bool quadCrossRect[4][4];

		bool quadIn[4] = {true, true, true, true};

		int foundCounter = 0;

		for (int i = 3; i >= 0; i--)
		{
			if (otherQuad[i].y <= planeRect.y)
			{
				quadCrossRect[0][i] = true;
			}
			else
			{
				quadCrossRect[0][i] = false;
				quadIn[i] = false;
			}

			if (otherQuad[i].x >= -planeRect.x)
			{
				quadCrossRect[1][i] = true;
			}
			else
			{
				quadCrossRect[1][i] = false;
				quadIn[i] = false;
			}

			if (otherQuad[i].y >= -planeRect.y)
			{
				quadCrossRect[2][i] = true;
			}
			else
			{
				quadCrossRect[2][i] = false;
				quadIn[i] = false;
			}

			if (otherQuad[i].x <= planeRect.x)
			{
				quadCrossRect[3][i] = true;
			}
			else
			{
				quadCrossRect[3][i] = false;
				quadIn[i] = false;
			}
		}

		for (int i = 3; i >= 0; i--)
		{
			if (quadIn[i])
			{
				loadGeoPairPointPlane(bOther, bPlane, i, otherPlaneID, planeID);
				foundCounter++;
			}
		}

		if (foundCounter == 4)
			return foundCounter;
		else
		{
			bool rectCrossQuad[4][4];
			G3D::Vector2 rect[4];
			rect[0] = G3D::Vector2(planeRect.x, planeRect.y);
			rect[1] = G3D::Vector2(-planeRect.x, planeRect.y);
			rect[2] = G3D::Vector2(-planeRect.x, -planeRect.y);
			rect[3] = G3D::Vector2(planeRect.x, -planeRect.y);

			bool rectIn[4] = {true, true, true, true};

			for (int i = 3; i >= 0; i--)
			{
				G3D::Vector2& current = otherQuad[i];
				G3D::Vector2& currentO = otherQuad[(i + 3) % 4];
				for (int j = 0; j < 4; j++)
				{
					G3D::Vector2 math1 = rect[j] - current;
					G3D::Vector2 math2 = currentO - current;

					if ((math2.x * math1.y) - (math2.y * math1.x) >= 0.0f)
					{
						rectCrossQuad[i][j] = true;
					}
					else
					{
						rectCrossQuad[i][j] = false;
						rectIn[j] = false;
					}
				}
			}

			int wasZero = foundCounter == 0;

			for (int i = 0; i < 4; i++)
			{
				if (rectIn[i])
				{
					loadGeoPairPointPlane(bPlane, bOther, i, planeID, otherPlaneID);
					foundCounter++;
				}
			}

			if (wasZero && foundCounter == 4)
				return foundCounter;
			else
			{
				for (int i = 0; i < 4; i++)
				{
					for (int j = 3; j >= 0; j--)
					{
						if (quadCrossRect[i][j] != quadCrossRect[i][(j + 3) % 4] &&
						    rectCrossQuad[j][i] != rectCrossQuad[j][(i + 1) % 4])
						{
							loadGeoPairEdgeEdgePlane(bOther, bPlane,
							    block(bOther)->faceVertexToEdge(otherPlaneID, (j + 3) % 4),
							    block(bPlane)->faceVertexToEdge(planeID, i));
							foundCounter++;
						}
					}
				}
				return foundCounter;
			}
		}
	}

	// Picks the reference face and builds contact points against the other block.
	int BlockBlockContact::computePlaneContact()
	{
		if (feature[0] >= 0)
		{
			planeID = (NormalId)feature[0];
			bPlane = 0;
			bOther = 1;
		}
		else
		{
			planeID = (NormalId)feature[1];
			bPlane = 1;
			bOther = 0;
		}
		const G3D::CoordinateFrame& otherFrame = getPrimitive(bOther)->getBody()->getPVUnsafe().position;
		const G3D::CoordinateFrame& planeFrame = getPrimitive(bPlane)->getBody()->getPVUnsafe().position;
		G3D::CoordinateFrame otherToPlane = planeFrame.inverse() * otherFrame;
		Block& otherBlock = *block(bOther);
		Block& planeBlock = *block(bPlane);
		G3D::Vector3 n = Math::getWorldNormal(planeID, planeFrame);
		otherPlaneID = Math::getClosestObjectNormalId(-n, otherFrame.rotation);
		G3D::Vector2 planeRect = planeBlock.getProjectedVertex(*planeBlock.getFaceVertex(planeID, 0), planeID);
		G3D::Vector2 otherQuad[4];
		for (int i = 0; i < 4; i++)
		{
			const G3D::Vector3& v = *otherBlock.getFaceVertex(otherPlaneID, i);
			G3D::Vector3 world = otherToPlane.pointToWorldSpace(v);
			otherQuad[i] = otherBlock.getProjectedVertex(world, planeID);
		}
		return intersectRectQuad(planeRect, otherQuad);
	}

	// Updates block-block connectors and reports whether they are touching.
	bool BlockBlockContact::stepContact()
	{
		if (Primitive::aaBoxCollide(*getPrimitive(0), *getPrimitive(1)) && getBestPlaneEdge(0.0f))
			separation = -1.0f;
		else
			separation = 1e9f;
		updateConnectors();
		return separation <= 0.0f;
	}

	// own).
	inline Ball* BallBallContact::ball(int i)
	{
		return static_cast<Ball*>(getPrimitive(i)->getGeometry());
	}

	// True if two balls overlap by more than the allowed amount.
	bool BallBallContact::computeIsColliding(float overlapIgnored)
	{
		float b0Radius = ball(0)->getRadius();
		float b1Radius = ball(1)->getRadius();

		G3D::Vector3 delta = getPrimitive(1)->getBody()->getPVUnsafe().position.translation -
		                     getPrimitive(0)->getBody()->getPVUnsafe().position.translation;
		float b0b1RadiusSum = b0Radius + b1Radius;

		if (b0b1RadiusSum > Math::longestVector3Component(delta))
			return delta.magnitude() < (b0b1RadiusSum - overlapIgnored);
		else
			return false;
	}

	// Creates or updates the single connector between two colliding balls.
	bool BallBallContact::stepContact()
	{
		if (BallBallContact::computeIsColliding(0.0f))
		{
			if (inStage(kernelStageType))
			{
				if (!ballBallConnector)
					ballBallConnector = createConnector(getPrimitive(0)->getBody(), getPrimitive(1)->getBody());

				ballBallConnector->setBallBall(ball(0)->getRadius(), ball(1)->getRadius());
			}
			return true;
		}
		else
		{
			deleteAllConnectors();
		}

		return false;
	}

	Contact::Contact(Primitive* prim0, Primitive* prim1)
	    : Edge(prim0, prim1),
	      lastContactStep(-1),
	      steppingIndex(-1),
	      jointK(0),
	      elasticJointK(0),
	      kFriction(0)
	{
	}

	// Removes a connector from the kernel and frees it.
	void Contact::deleteConnector(ContactConnector*& c)
	{
		getKernel()->removeConnector(c);
		delete c;
		c = NULL;
	}

	// Ball-block overlap test that discards the extra detail.
	bool BallBlockContact::computeIsColliding(float overlapIgnored)
	{
		int onBorder;
		G3D::Vector3int16 clip;
		G3D::Vector3 projectionInBlock;
		return computeIsColliding(onBorder, clip, projectionInBlock, overlapIgnored);
	}

	// Recomputes friction and stiffness from the two parts' material values.
	void Contact::onPrimitiveContactParametersChanged()
	{
		Primitive* prim0 = getPrimitive(0);
		Primitive* prim1 = getPrimitive(1);

		kFriction = std::min(prim0->getFriction(), prim1->getFriction());
		float elasticity = std::min(prim0->getElasticity(), prim1->getElasticity());

		jointK = std::min(prim0->getJointK(), prim1->getJointK());
		elasticJointK = Constants::getElasticMultiplier(elasticity) * jointK;
	}

	int Contact::contactPairMatches;
	int Contact::contactPairMisses;
	int Contact::contactFeatureMatches;
	int Contact::contactFeatureMisses;

	// Fraction of connector matches that reused an old connector, or -1 with no data.
	float BlockBlockContact::contactPairHitRatio()
	{
		int sum = contactPairMatches + contactPairMisses;
		if (sum == 0)
			return -1.0f;
		else
			return (float)contactPairMatches / sum;
	}

	// Fraction of feature checks that matched, or -1 with no data.
	float BlockBlockContact::contactFeatureHitRatio()
	{
		int n = contactFeatureMatches + contactFeatureMisses;
		if (n == 0)
			return -1.0f;
		return (float)contactFeatureMatches / n;
	}

	// Creates a connector between two bodies and adds it to the kernel.
	ContactConnector* Contact::createConnector(Body* b0, Body* b1)
	{
		ContactConnector* answer = new ContactConnector(jointK, elasticJointK, kFriction);
		answer->setBody(0, b0);
		answer->setBody(1, b1);
		getKernel()->insertConnector(answer);
		return answer;
	}

	// Steps the contact and reports new touches.
	bool Contact::step(int uiStepId)
	{
		bool result = stepContact();
		if (result)
		{
			if (lastContactStep == -1)
				Primitive::onNewTouch(getPrimitive(0), getPrimitive(1));
			lastContactStep = uiStepId;
		}
		else if (lastContactStep < uiStepId)
		{
			lastContactStep = -1;
		}
		return result;
	}

	// True if the parts are within a margin of touching but do not overlap.
	bool Contact::computeIsAdjacent(float spaceAllowed)
	{
		if (computeIsColliding(spaceAllowed))
			return false;
		else
			return computeIsColliding(-spaceAllowed);
	}

	// their own).

	// Tests a ball against a block and returns where on the block it touches.
	bool BallBlockContact::computeIsColliding(
	    int& onBorder, G3D::Vector3int16& clip, G3D::Vector3& projectionInBlock, float overlapIgnored)
	{
		Primitive* ballPrimitive = ballPrim();
		Primitive* blockPrimitive = blockPrim();

		if (Primitive::aaBoxCollide(*ballPrimitive, *blockPrimitive))
		{
			Body* ballBody = ballPrimitive->getBody();
			Body* blockBody = blockPrimitive->getBody();

			const PV& ballPV = ballBody->getPVUnsafe();
			const PV& blockPV = blockBody->getPVUnsafe();

			G3D::Vector3 blockToBall = ballPV.position.translation - blockPV.position.translation;

			projectionInBlock = blockPV.position.rotation.transpose() * blockToBall;

			block()->projectToFace(projectionInBlock, clip, onBorder);

			G3D::Vector3 blockPtWorld = blockPV.position.pointToWorldSpace(projectionInBlock);

			return (blockPtWorld - ballPV.position.translation).magnitude() < ball()->getRadius() - overlapIgnored;
		}

		return false;
	}

	// Creates or updates the connector for a ball touching a block.
	bool BallBlockContact::stepContact()
	{
		G3D::Vector3int16 clip(0, 0, 0);
		G3D::Vector3 projectionInBlock(0.0f, 0.0f, 0.0f);
		int onBorder;

		if (BallBlockContact::computeIsColliding(onBorder, clip, projectionInBlock, 0.0f))
		{
			if (inStage(kernelStageType))
			{
				if (!ballBlockConnector)
					ballBlockConnector = createConnector(ballPrim()->getBody(), blockPrim()->getBody());

				const G3D::Vector3* offset;
				NormalId normId;
				GeoPairType ballInsideType;

				if (onBorder)
					ballInsideType = block()->getBallBlockInfo(onBorder, clip, offset, normId);
				else
					ballInsideType = block()->getBallInsideInfo(projectionInBlock, offset, normId);

				ballBlockConnector->setBallBlock(ball()->getRadius(), offset, normId, ballInsideType);
			}
			return true;
		}
		else
		{
			deleteAllConnectors();
		}

		return false;
	}

	// Sets up a connector for a block corner against a face.
	void BlockBlockContact::loadGeoPairPointPlane(
	    int pointBody, int planeBody, int pointID, NormalId pointFaceID, NormalId planeFaceID)
	{
		ContactConnector* matched = matchContactConnector(getPrimitive(pointBody)->getBody(),
		    getPrimitive(planeBody)->getBody(), POINT_PLANE_PAIR, pointID, planeFaceID);

		matched->getGeoPair().setPointPlane(planeFaceID, pointID,
		    static_cast<Block*>(getPrimitive(pointBody)->getGeometry())->getFaceVertex(pointFaceID, pointID),
		    static_cast<Block*>(getPrimitive(planeBody)->getGeometry())->getFaceVertex(planeFaceID, 0));
	}

	// Sets up a connector between two block edges.
	void BlockBlockContact::loadGeoPairEdgeEdge(int b0, int b1, int edge0, int edge1)
	{
		NormalId edgeNormal0 = block(b0)->getEdgeNormal(edge0);
		NormalId edgeNormal1 = block(b1)->getEdgeNormal(edge1);

		Body* body1 = getPrimitive(b1)->getBody();
		Body* body0 = getPrimitive(b0)->getBody();
		ContactConnector* matched = matchContactConnector(body0, body1, EDGE_EDGE_PAIR, edgeNormal0, edgeNormal1);

		const G3D::Vector3* offset1 = static_cast<Block*>((&prim0)[b1]->geometry)->getEdgeVertex(edge1);
		const G3D::Vector3* offset0 = static_cast<Block*>((&prim0)[b0]->geometry)->getEdgeVertex(edge0);
		matched->setEdgeEdge(offset0, offset1, edgeNormal0, edgeNormal1);
	}
}

#pragma float_control(precise, on, push)

namespace RBX
{
	// Initialises the cached separation and feature state.
	BlockBlockContact::BlockBlockContact(Primitive* p0, Primitive* p1) : Contact(p0, p1)
	{
		separation = 1e9f;
		feature[0] = -1;
		feature[1] = -1;
		cachedBody = 0;
		cachedAxis = 0;
		separatingAxisId = 0;
		separatingBodyId = 0;
	}

	int BlockBlockContact::numConnectors() const
	{
		return connectors.size();
	}

	ContactConnector* BlockBlockContact::getConnector(int i)
	{
		return connectors[i];
	}

	void BlockBlockContact::deleteAllConnectors()
	{
		for (int i = 0; i < connectors.size(); ++i)
		{
			ContactConnector*& c = connectors[i];
			getKernel()->removeConnector(c);
			delete c;
			c = NULL;
		}
		connectors.fastClear();
		matched.fastClear();
	}

	// From the last connector down, removes every connector whose GeoPair was not matched.
	void BlockBlockContact::deleteUnmatchedConnectors()
	{
		for (int i = connectors.size() - 1; i >= 0; i--)
		{
			if (!matched[i] || !connectors[i]->isGeoPairWithinTolerance())
			{
				ContactConnector* connector = connectors[i];
				connectors.fastRemove(i);
				matched.fastRemove(i);
				getKernel()->removeConnector(connector);
				delete connector;
			}
		}
	}

	// Rebuilds connectors for the current contact and deletes the unused ones.
	void BlockBlockContact::updateConnectors()
	{
		if (separation <= 0.0f)
		{
			if (inStage((IStage::StageType)7))
			{
				matched.resize(connectors.size(), false);
				for (int i = 0; i < connectors.size(); ++i)
					matched[i] = false;

				if (planeContact)
					computePlaneContact();
				else
					loadGeoPairEdgeEdge(0, 1, feature[0] - 6, feature[1] - 6);

				deleteUnmatchedConnectors();
			}
		}
		else
		{
			deleteAllConnectors();
			feature[0] = -1;
			feature[1] = -1;
		}
	}
}
#pragma float_control(pop)

namespace RBX
{
	// Clears the point and connector slots.
	void MultiJoint::init(int numBreaking)
	{
		numBreakingConnectors = numBreaking;
		numConnector = 0;

		for (int i = 0; i < 4; i++)
		{
			point[(i * 2)] = NULL;
			point[(i * 2) + 1] = NULL;
			connector[i] = NULL;
		}
	}

	MultiJoint::MultiJoint(int numBreaking) : Joint()
	{
		init(numBreaking);
	}

	MultiJoint::MultiJoint(Primitive* p0, Primitive* p1, const G3D::CoordinateFrame& jointCoord0,
	    const G3D::CoordinateFrame& jointCoord1, int numBreaking)
	    : Joint(p0, p1, jointCoord0, jointCoord1)
	{
		init(numBreaking);
	}

	MultiJoint::~MultiJoint() {}

	void MultiJoint::putInKernel(Kernel* _kernel)
	{
		IPipelined::putInKernel(_kernel);
	}

	// Stores a connector and its points and adds it to the physics kernel.
	void MultiJoint::addToMultiJoint(Point* point0, Point* point1, Connector* _connector)
	{
		point[(numConnector * 2)] = point0;
		point[(numConnector * 2) + 1] = point1;
		connector[numConnector] = _connector;

		getKernel()->insertConnector(_connector);
		++numConnector;
	}

	Point* MultiJoint::getPoint(int id)
	{
		return point[id];
	}

	// Removes and frees all connectors and points.
	void MultiJoint::removeFromKernel()
	{
		for (int i = 0; i < numConnector; i++)
		{
			getKernel()->removeConnector(connector[i]);
			delete connector[i];

			getKernel()->deletePoint(point[(i * 2)]);
			getKernel()->deletePoint(point[(i * 2) + 1]);
			point[(i * 2)] = NULL;
			point[(i * 2) + 1] = NULL;
			connector[i] = NULL;
		}

		numConnector = 0;

		IPipelined::removeFromKernel();
	}

	// Reports whether any breakable connector has broken.
	bool MultiJoint::isBroken() const
	{
		for (int i = 0; i < numBreakingConnectors; i++)
		{
			if (connector[i]->getBroken())
				return true;
		}

		return false;
	}

	float MultiJoint::getJointK()
	{
		return std::min(getPrimitive(0)->getJointK(), getPrimitive(1)->getJointK());
	}
}
