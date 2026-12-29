// SleepStage.cpp
// Physics stage that decides which assemblies sleep or wake and which contacts are stepped.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/SleepStage.h"
#include "v8world/SimJobStage.h"
#include "v8world/Joint.h"
#include "v8world/World.h"

#include "v8world/SpatialHash.h"
#include "v8world/ContactManager.h"
#include <G3D/AABox.h>
#include <G3D/CollisionDetection.h>
#include "v8world/TreeStage.h"
#include "v8world/AssemblyStage.h"
#include "util/RunStateOwner.h"
#include "v8datamodel/DataModel.h"
#include "GlobalSettingsValues.h"
#include "reflection/signal.inl"
#include <boost/thread/xtime.hpp>
#include "util/Log.h"
#include <atlpath.h>
#include "util/FileSystem.h"
#include "v8datamodel/Stats.h"
#include "reflection/Metadata.h"
#include "CRenderSettings.h"
#include "v8datamodel/Backpack.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/DebugSettings.h"
#include "v8datamodel/Feature.h"
#include "v8datamodel/Flag.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/GameSettings.h"
#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/Value.h"
#include "v8datamodel/Lighting.h"
#include "gui/ProfanityFilter.h"
#include <boost/algorithm/string.hpp>

namespace RBX
{
	class Joint;
	class JointSort
	{
	public:
		static bool lighterJoint(const Joint* a, const Joint* b);
	};

	// Wakes or sleeps assemblies, then steps the next stage.
	void SleepStage::stepWorld(int worldStepId, int newUiStepId, bool newThrottling, bool moveBodiesTest)
	{
		throttling = newThrottling;
		uiStepId = newUiStepId;
		if (moveBodiesTest)
			wakeAllAssemblies();
		else
			stepContactsAndSleep(worldStepId);
		getDownstream()->stepWorld(worldStepId, uiStepId, throttling, moveBodiesTest);
	}

	// Wakes every pending or sleeping assembly.
	void SleepStage::wakeAllAssemblies()
	{
		wakeAssemblies(wakePending, 0, Sim::WAKE_PENDING);
		wakeAssemblies(recursiveWakePending, 0, Sim::RECURSIVE_WAKE_PENDING);
		wakeAssemblies(sleepingChecking, 0, Sim::SLEEPING_CHECKING);
		wakeAssemblies(sleepingDeeply, 0, Sim::SLEEPING_DEEPLY);
	}

	// Reports contact counts for statistics.
	int SleepStage::getMetric(MetricType metricType)
	{
		switch (metricType)
		{
			case NUM_CONTACTSTAGE_CONTACTS:
				return numContactsInStage;
			case NUM_STEPPING_CONTACTS:
				return steppingContacts.size();
			case NUM_TOUCHING_CONTACTS:
				return numContactsInKernel;
			default:
				return static_cast<IWorldStage*>(getDownstream())->getMetric(metricType);
		}
	}

	// Inline copy of isMoving below, expanded into stepContacts.
	static inline bool isMovingInline(Assembly* a)
	{
		SleepInfo* info = a->getSleepInfo();
		if (!info)
			return false;
		Sim::AssemblyState state = info->state;
		return state == Sim::AWAKE || state == Sim::RECURSIVE_WAKE_PENDING || state == Sim::WAKE_PENDING;
	}

	static inline bool atLeastOneInline(Assembly* a0, Assembly* a1)
	{
		return isMovingInline(a0) || isMovingInline(a1);
	}

	// Steps contacts involving moving assemblies and updates their touch state.
	void SleepStage::stepContacts(ContactList& contacts)
	{
		for (int i = 0; i < contacts.size(); i++)
		{
			Contact* c = contacts[i];

			Primitive* p0 = c->getPrimitive(0);
			Primitive* p1 = c->getPrimitive(1);

			if (!throttling || !p0->getBody()->getCanThrottle() || !p1->getBody()->getCanThrottle())
			{
				bool moving = atLeastOneInline(p0->getAssemblyNoCheck(), p1->getAssemblyNoCheck());

				bool touching = c->step(uiStepId);

				bool canCollide = !p0->getDragging() && !p0->getCanSleep() && !p1->getDragging() && !p1->getCanSleep();

				Sim::EdgeState edgeState = c->getEdgeState();
				bool wasTouching = edgeState == Sim::TOUCHING;

				Sim::EdgeState state;
				if (moving)
					state = touching && canCollide ? Sim::TOUCHING : Sim::STEPPING;
				else if (wasTouching && touching && canCollide)
					state = Sim::TOUCHING_SLEEPING;
				else
					state = Sim::SLEEPING;

				if (state != edgeState)
				{
					switch (state)
					{
						case Sim::SLEEPING:
							toSleeping.push_back(c);
							break;
						case Sim::TOUCHING_SLEEPING:
							toTouchingSleeping.push_back(c);
							break;
						case Sim::STEPPING:
							toStepping.push_back(c);
							break;
						case Sim::TOUCHING:
							toTouching.push_back(c);
							break;
					}
				}
			}
		}

		changeContactState(toSleeping, Sim::SLEEPING);
		changeContactState(toStepping, Sim::STEPPING);
		changeContactState(toTouching, Sim::TOUCHING);
		changeContactState(toTouchingSleeping, Sim::TOUCHING_SLEEPING);
		toSleeping.resize(0);
		toStepping.resize(0);
		toTouching.resize(0);
		toTouchingSleeping.resize(0);
	}

	// Runs one step of waking, collision, joints and sleep checks.
	void SleepStage::stepContactsAndSleep(int worldStepId)
	{
		{
			Profiling::Mark mark(*profilingWake, false);
			wakeAssemblies(recursiveWakePending, 8, Sim::RECURSIVE_WAKE_PENDING);
			wakeAssemblies(wakePending, 0, Sim::WAKE_PENDING);
		}
		{
			Profiling::Mark mark(*profilingCollision, false);
			stepContacts(steppingContacts);
			wakeAssemblies(recursiveWakePending, 8, Sim::RECURSIVE_WAKE_PENDING);
			wakeAssemblies(wakePending, 0, Sim::WAKE_PENDING);
		}
		{
			Profiling::Mark mark(*profilingSleep, false);
			stepAssembliesAwake();
			if (worldStepId % 4 == 0)
				stepAssembliesSleepingChecking();
			wakeAssemblies(wakePending, 0, Sim::WAKE_PENDING);
		}
		stepContacts(touchingContacts);
		wakeAssemblies(recursiveWakePending, 8, Sim::RECURSIVE_WAKE_PENDING);
		wakeAssemblies(wakePending, 0, Sim::WAKE_PENDING);
		stepJoints();
	}

	Sim::AssemblyState SleepStage::getState(Assembly* a)
	{
		return a->inPipeline() && a->reachedStage(this) ? a->getSleepInfo()->state : Sim::ANCHORED;
	}

	// Returns true if an awake assembly is moving too much for neighbours to sleep.
	bool SleepStage::preventNeighborSleep(Assembly* a)
	{
		if (a->inPipeline() && a->inOrDownstreamOfStage(this) && a->getSleepInfo()->state == Sim::AWAKE)
		{
			if (!okNeighborSleep(a))
			{
				return true;
			}
		}

		return false;
	}

	// Queues a wake, optionally spreading to neighbours.
	void SleepStage::onWakeUpRequest(Assembly* a, bool recursive)
	{
		if (a->inPipeline() && a->inOrDownstreamOfStage(this))
		{
			if (recursive)
			{
				externalBodyForceAdded = true;
				recursiveWakeEvent(a);
			}
			else
			{
				wakeEvent(a);
			}
		}
	}

	// Returns the assembly set that holds a given state.
	SleepStage::AssemblySet* SleepStage::stateToSet(Sim::AssemblyState state)
	{
		switch (state)
		{
			case Sim::RECURSIVE_WAKE_PENDING:
				return &recursiveWakePending;
			case Sim::WAKE_PENDING:
				return &wakePending;
			case Sim::SLEEPING_CHECKING:
				return &sleepingChecking;
			case Sim::SLEEPING_DEEPLY:
				return &sleepingDeeply;
			case Sim::REMOVED:
				return &removed;
			default:
				return &awake;
		}
	}

	// Moves an assembly between state sets and applies the side effects.
	void SleepStage::changeAssemblyState(Assembly* a, Sim::AssemblyState newState)
	{
		Sim::AssemblyState oldState = getState(a);

		AssemblySet* oldSet = stateToSet(oldState);
		AssemblySet* newSet = stateToSet(newState);
		oldSet->erase(a);
		newSet->insert(a);

		if ((oldState == Sim::SLEEPING_CHECKING || oldState == Sim::SLEEPING_DEEPLY) &&
		    newState != Sim::SLEEPING_CHECKING && newState != Sim::SLEEPING_DEEPLY)
		{
			a->getRootClump()->getRootPrimitive()->getBody()->resetAccumulators();
		}

		if (newState == Sim::AWAKE)
		{
			if (!a->downstreamOfStage(this))
			{
				static_cast<SimJobStage*>(getDownstream())->addAssembly(a);
			}
		}
		else if (newState == Sim::SLEEPING_CHECKING || newState == Sim::SLEEPING_DEEPLY)
		{
			a->getRootClump()->getRootPrimitive()->getBody()->setVelocity(Velocity::zero());
		}

		if (newState == Sim::SLEEPING_CHECKING || newState == Sim::SLEEPING_DEEPLY || newState == Sim::REMOVED)
		{
			if (a->downstreamOfStage(this))
			{
				static_cast<SimJobStage*>(getDownstream())->removeAssembly(a);
			}
		}

		resetSleepCount(a);
		a->getSleepInfo()->state = newState;
	}

	// Starts or stops stepping a joint and passes it downstream or back.
	void SleepStage::changeJointState(Joint* j, Sim::EdgeState newState)
	{
		bool wasStepping = j->getEdgeState() == Sim::STEPPING, isStepping = newState == Sim::STEPPING;

		if (wasStepping != isStepping)
		{
			if (wasStepping)
			{
				steppingJoints.erase(j);
				static_cast<IWorldStage*>(getDownstream())->onEdgeRemoving(j);
			}
			else
			{
				steppingJoints.insert(j);
				static_cast<IWorldStage*>(getDownstream())->onEdgeAdded(j);
			}
		}

		j->setEdgeState(newState);
	}

	// Applies a new state to each joint.
	void SleepStage::changeJointState(const std::vector<Joint*>& joints, Sim::EdgeState newState)
	{
		for (unsigned int i = 0; i < joints.size(); i++)
		{
			changeJointState(joints[i], newState);
		}
	}

	// Applies a new state to each contact.
	void SleepStage::changeContactState(const std::vector<Contact*>& contacts, Sim::EdgeState newState)
	{
		for (unsigned int i = 0; i < contacts.size(); i++)
		{
			changeContactState(contacts[i], newState);
		}
	}

	// Applies a new state to each assembly.
	void SleepStage::changeAssemblyState(const std::vector<Assembly*>& assemblies, Sim::AssemblyState newState)
	{
		for (unsigned int i = 0; i < assemblies.size(); i++)
		{
			changeAssemblyState(assemblies[i], newState);
		}
	}

	// Marks an assembly to wake next step.
	void SleepStage::wakeEvent(Assembly* a)
	{
		Sim::AssemblyState state = getState(a);

		if (state != Sim::ANCHORED && state != Sim::WAKE_PENDING && state != Sim::RECURSIVE_WAKE_PENDING)
		{
			changeAssemblyState(a, Sim::WAKE_PENDING);
		}
	}

	// Marks an assembly and its neighbours to wake.
	void SleepStage::recursiveWakeEvent(Assembly* a)
	{
		Sim::AssemblyState state = getState(a);

		if (state != Sim::ANCHORED && state != Sim::RECURSIVE_WAKE_PENDING)
		{
			changeAssemblyState(a, Sim::RECURSIVE_WAKE_PENDING);
		}
	}

	// Wakes assemblies when a contact is touched. The shipped code wakes primitive 0 twice, not each primitive.
	void SleepStage::touchEvent(Contact* c)
	{
		for (int i = 0; i < 2; i++)
		{
			Assembly* assembly = c->getPrimitive(0)->getAssemblyNoCheck();
			recursiveWakeEvent(assembly);
		}
	}

	// Wakes both assemblies of an edge.
	void SleepStage::wakeEvent(Edge* e)
	{
		for (int i = 0; i < 2; i++)
		{
			wakeEvent(e->getPrimitive(i)->getAssembly());
		}
	}

	// Moves a sleeping edge back to its active state.
	void SleepStage::wakeEdge(Edge* e)
	{
		Sim::EdgeState state = e->getEdgeState();

		if (e->getEdgeType() == Edge::CONTACT)
		{
			if (state == Sim::TOUCHING_SLEEPING)
			{
				changeContactState(static_cast<Contact*>(e), Sim::TOUCHING);
			}
			else if (state == Sim::SLEEPING)
			{
				changeContactState(static_cast<Contact*>(e), Sim::STEPPING);
			}
		}
		else if (state == Sim::SLEEPING)
		{
			changeJointState(static_cast<Joint*>(e), Sim::STEPPING);
		}
	}

	// Changes a contact's state, updating the stepping list and kernel.
	void SleepStage::changeContactState(Contact* c, Sim::EdgeState newState)
	{
		Sim::EdgeState currentState = c->getEdgeState();

		bool wasStepping = currentState == Sim::STEPPING;
		bool wasTouching = currentState == Sim::TOUCHING;
		bool desiredInStepping = newState == Sim::STEPPING;
		bool isTouching = newState == Sim::TOUCHING;

		if (wasStepping != desiredInStepping)
		{
			if (wasStepping)
			{
				steppingContacts.fastRemove(c);
			}
		}

		if (wasTouching != isTouching)
		{
			if (wasTouching)
			{
				touchingContacts.fastRemove(c);
			}
		}

		if (wasStepping != desiredInStepping)
		{
			if (desiredInStepping)
			{
				steppingContacts.fastAppend(c);
			}
		}

		if (wasTouching != isTouching)
		{
			if (isTouching)
			{
				touchingContacts.fastAppend(c);
			}
		}

		bool wasInKernel = currentState == Sim::TOUCHING;
		bool desiredInKernel = newState == Sim::TOUCHING;
		if (wasInKernel != desiredInKernel)
		{
			if (wasInKernel)
			{
				static_cast<IWorldStage*>(getDownstream())->onEdgeRemoving(c);
				numContactsInKernel--;
			}
			else
			{
				static_cast<IWorldStage*>(getDownstream())->onEdgeAdded(c);
				numContactsInKernel++;
			}
		}

		if (currentState == Sim::STEPPING && newState == Sim::TOUCHING)
		{
			touchEvent(c);
		}
		else if (currentState == Sim::TOUCHING && newState == Sim::STEPPING)
		{
			wakeEvent(c);
		}

		c->setEdgeState(newState);
	}

	// Accepts a new contact or joint.
	void SleepStage::onEdgeAdded(Edge* e)
	{
		Assembly* a0 = e->getPrimitive(0)->getAssemblyNoCheck();
		Assembly* a1 = e->getPrimitive(1)->getAssemblyNoCheck();

		e->putInStage(this);

		if (e->getEdgeType() == Edge::CONTACT)
		{
			steppingContacts.fastAppend(static_cast<Contact*>(e));
			e->setEdgeState(Sim::STEPPING);
			numContactsInStage++;
		}
		else
		{
			e->setEdgeState(Sim::SLEEPING);
			changeJointState(static_cast<Joint*>(e), Sim::STEPPING);
		}
	}

	// Removes a contact or joint, waking what it touched.
	void SleepStage::onEdgeRemoving(Edge* e)
	{
		if (e->getEdgeType() == Edge::CONTACT)
		{
			if (e->getEdgeState() == Sim::TOUCHING_SLEEPING || e->getEdgeState() == Sim::TOUCHING)
			{
				wakeEvent(e);
			}

			if (e->getEdgeState() != Sim::SLEEPING)
			{
				changeContactState(static_cast<Contact*>(e), Sim::SLEEPING);
			}

			numContactsInStage--;
		}
		else if (e->getEdgeState() == Sim::SLEEPING)
		{
			wakeEvent(e);
		}
		else
		{
			changeJointState(static_cast<Joint*>(e), Sim::SLEEPING);
		}

		e->setEdgeState(Sim::UNDEFINED);
		e->removeFromStage(this);
	}

	// Sets up sleep info for a new assembly and queues it to wake.
	void SleepStage::onAssemblyAdded(Assembly* a)
	{
		a->putInStage(this);
		a->setSleepInfo(new SleepInfo());
		a->getRootClump()->getRootPrimitive()->getBody()->resetAccumulators();
		wakePending.insert(a);
		getWorld()->notifyAssemblyPhysics(a, true);
	}

	// Removes an assembly and deletes its sleep info.
	void SleepStage::onAssemblyRemoving(Assembly* a)
	{
		changeAssemblyState(a, Sim::REMOVED);
		getWorld()->notifyAssemblyPhysics(a, false);
		removed.erase(a);
		delete a->getSleepInfo();
		a->setSleepInfo(NULL);
		a->removeFromStage(this);
	}

	// Wakes an assembly and its neighbours out to a limited depth.
	void SleepStage::wakeAssemblyAndNeighbors(Assembly* a, std::deque<Assembly*>& toWake, int recurseDepth)
	{
		Sim::AssemblyState state = getState(a);
		int depth = a->sleepStepCount;

		if (state != Sim::ANCHORED)
		{
			if (state != Sim::AWAKE)
			{
				changeAssemblyState(a, Sim::AWAKE);
			}

			const G3D::Array<Edge*>& edges = a->getExternalEdges();

			for (int i = 0; i < edges.size(); i++)
			{
				Edge* edge = edges[i];
				if (edgeIsAwake(edge))
				{
					wakeEdge(edge);

					if (isAffecting(edge))
					{
						Assembly* other = a->otherAssembly(edge);

						if (depth < recurseDepth)
						{
							if (externalBodyForceAdded || getState(other) != Sim::AWAKE)
							{
								if (other->sleepStepId != wakePassId)
								{
									other->sleepStepId = wakePassId;
									other->sleepStepCount = depth + 1;
									toWake.push_back(other);
								}
							}
						}
						else if (getState(other) == Sim::SLEEPING_DEEPLY)
						{
							changeAssemblyState(other, Sim::SLEEPING_CHECKING);
						}
					}
				}
			}
		}
	}

	// Wakes a set of assemblies and spreads to neighbours.
	void SleepStage::wakeAssemblies(const AssemblySet& assemblies, int recurseDepth, Sim::AssemblyState state)
	{
		std::deque<Assembly*> toWake;

		wakePassId++;

		for (AssemblySet::const_iterator it = assemblies.begin(); it != assemblies.end(); ++it)
		{
			Assembly* a = *it;
			a->sleepStepId = wakePassId;
			a->sleepStepCount = 0;
			toWake.push_back(a);
		}

		while (!toWake.empty())
		{
			Assembly* a = toWake.front();
			toWake.pop_front();
			wakeAssemblyAndNeighbors(a, toWake, recurseDepth);
			a->sleepStepCount = -1;
		}

		externalBodyForceAdded = false;
	}

	// Keep this spelling: the written-out form merges the AWAKE return.
	bool SleepStage::computeCanSleep(Assembly* a)
	{
		return !Primitive::disableSleep && a->getCanSleep();
	}

	// Decides whether an assembly should be awake or sleeping from itself and neighbours.
	Sim::AssemblyState SleepStage::computeAssemblyState(Assembly* a)
	{
		if (!computeCanSleep(a))
		{
			return Sim::AWAKE;
		}

		bool allNeighborsSleeping = true;
		const G3D::Array<Edge*>& edges = a->getExternalEdges();

		for (int i = 0; i < edges.size(); i++)
		{
			Edge* edge = edges[i];
			if (edgeIsAwake(edge))
			{
				if (isAffecting(edge))
				{
					Assembly* other = a->otherAssembly(edge);
					if (getState(other) == Sim::AWAKE)
					{
						allNeighborsSleeping = false;

						if (forceNeighborAwake(other))
						{
							return Sim::AWAKE;
						}
					}
				}
			}
		}

		if (allNeighborsSleeping)
		{
			return Sim::SLEEPING_DEEPLY;
		}

		return Sim::SLEEPING_CHECKING;
	}

	// Returns true if the assembly is still and no neighbour keeps it awake.
	bool SleepStage::shouldSleep(Assembly* a)
	{
		if (!computeCanSleep(a))
		{
			return false;
		}

		if (!computeShouldSleep(a))
		{
			return false;
		}

		const G3D::Array<Edge*>& edges = a->getExternalEdges();

		for (int i = 0; i < edges.size(); i++)
		{
			Edge* edge = edges[i];
			if (edgeIsAwake(edge))
			{
				if (isAffecting(edge))
				{
					Assembly* other = a->otherAssembly(edge);
					if (preventNeighborSleep(other))
					{
						return false;
					}
				}
			}
		}

		return true;
	}

	// Returns true if the assembly is awake or about to wake.
	bool SleepStage::isMoving(Assembly* a)
	{
		SleepInfo* info = a->getSleepInfo();
		if (!info)
			return false;

		Sim::AssemblyState state = info->state;
		return state == Sim::AWAKE || state == Sim::RECURSIVE_WAKE_PENDING || state == Sim::WAKE_PENDING;
	}

	bool SleepStage::atLeastOneAssemblyMoving(Assembly* a0, Assembly* a1)
	{
		return isMoving(a0) || isMoving(a1);
	}

	bool SleepStage::canThrottle(Assembly* a)
	{
		return a->getRootClump()->getRootPrimitive()->getBody()->getCanThrottle();
	}

	// Steps joints on moving assemblies.
	void SleepStage::stepJoints()
	{
		JointSet::iterator it;

		for (it = steppingJoints.begin(); it != steppingJoints.end(); ++it)
		{
			Joint* j = *it;

			Primitive* prim0 = j->getPrimitive(0);
			Primitive* prim1 = j->getPrimitive(1);

			if (!throttling || !prim0->getBody()->getCanThrottle() || !prim1->getBody()->getCanThrottle())
			{
				if (!atLeastOneAssemblyMoving(prim0->getAssemblyNoCheck(), prim1->getAssemblyNoCheck()))
				{
					toSleepingJoints.push_back(j);
				}
			}
		}

		changeJointState(toSleepingJoints, Sim::SLEEPING);
		toSleepingJoints.resize(0);
	}

	// Counts quiet steps on awake assemblies and puts them to sleep.
	void SleepStage::stepAssembliesAwake()
	{
		for (AssemblySet::iterator it = awake.begin(); it != awake.end(); ++it)
		{
			Assembly* a = *it;

			if (!throttling || !canThrottle(a))
			{
				if (shouldSleep(a))
				{
					a->getSleepInfo()->sleepCount++;

					if (a->getSleepInfo()->sleepCount > 20)
					{
						toSleepingChecking.push_back(a);
					}
				}
				else
				{
					resetSleepCount(a);
				}
			}
		}

		changeAssemblyState(toSleepingChecking, Sim::SLEEPING_CHECKING);
		toSleepingChecking.resize(0);
	}

	// Rechecks assemblies that are checking sleep and changes their state.
	void SleepStage::stepAssembliesSleepingChecking()
	{
		for (AssemblySet::iterator it = sleepingChecking.begin(); it != sleepingChecking.end(); ++it)
		{
			Assembly* a = *it;

			Sim::AssemblyState state = computeAssemblyState(a);

			switch (state)
			{
				case Sim::AWAKE:
					toWake.push_back(a);
					break;

				case Sim::SLEEPING_DEEPLY:
					toDeep.push_back(a);
					break;
			}
		}

		changeAssemblyState(toWake, Sim::WAKE_PENDING);
		changeAssemblyState(toDeep, Sim::SLEEPING_DEEPLY);
		toWake.resize(0);
		toDeep.resize(0);
	}

	SleepStage::~SleepStage() {}
}

namespace
{
	inline float sleepTolerance()
	{
		return 0.02f;
	}
}

namespace RBX
{
	// Returns true if the assembly moved enough to force neighbours awake.
	bool SleepStage::forceNeighborAwake(Assembly* a)
	{
		G3D::CoordinateFrame cofm = a->getRootClump()->getRootPrimitive()->getBody()->getBranchCofmCoordinateFrame();
		float radius = a->getMaxRadius();
		bool withinTolerance =
		    a->getSleepInfo()->runningAverageState.withinTolerance(cofm, radius, 2.0f * sleepTolerance());

		return !withinTolerance;
	}

	// Returns true if the assembly is still enough to let neighbours sleep.
	bool SleepStage::okNeighborSleep(Assembly* a)
	{
		G3D::CoordinateFrame cofm = a->getRootClump()->getRootPrimitive()->getBody()->getBranchCofmCoordinateFrame();
		float radius = a->getMaxRadius();

		return a->getSleepInfo()->runningAverageState.withinTolerance(cofm, radius, sleepTolerance());
	}

	// Updates the movement average and returns true if within sleep tolerance.
	bool SleepStage::computeShouldSleep(Assembly* a)
	{
		G3D::CoordinateFrame cofm = a->getRootClump()->getRootPrimitive()->getBody()->getBranchCofmCoordinateFrame();
		float maxRadius = a->getMaxRadius();
		RunningAverageState& runningAverageState = a->getSleepInfo()->runningAverageState;

		runningAverageState.update(cofm, maxRadius);

		return runningAverageState.withinTolerance(cofm, maxRadius, sleepTolerance());
	}

	IStage::StageType SleepStage::getStageType()
	{
		return SLEEP_STAGE;
	}

	SleepStage::SleepStage(IStage* upstream, World* world)
	    : IWorldStage(upstream, new SimJobStage(this, world), world),
	      numContactsInStage(0),
	      numContactsInKernel(0),
	      throttling(false),
	      uiStepId(-1),
	      wakePassId(0),
	      externalBodyForceAdded(false),
	      profilingCollision(new Profiling::CodeProfiler("Collision")),
	      profilingWake(new Profiling::CodeProfiler("Wake")),
	      profilingSleep(new Profiling::CodeProfiler("Sleep"))
	{
	}

	void SpatialHash::onPrimitiveExtentsChanged(Primitive* p)
	{
		onPrimitiveExtentsChanged(p, p->getFastFuzzyExtents());
	}

	// Releases contacts with primitives that no longer share a cell.
	// INFERRED name.
	void SpatialHash::releaseUnsharedContacts(Primitive* p)
	{
		extraNodes.clear();
		Contact* contact = p->getFirstContact();
		while (contact)
		{
			Primitive* other = contact->otherPrimitive(p);
			contact = p->getNextContact(contact);
			if (!shareCommonGrid(p, other))
				extraNodes.append(other);
		}
		for (int i = 0; i < extraNodes.size(); ++i)
			contactManager->onReleasePair(p, extraNodes[i]);
	}

	// Unlinks a node, updates the tree and returns it to a free list.
	// INFERRED: helper names removeNodeFromHash, releaseTreeNode, removeTreeChild.
	void SpatialHash::destroyNode(SpatialNode* destroy)
	{
		SpatialNode* nextPrimitiveLink = destroy->nextPrimitiveLink;
		SpatialNode* prevPrimitiveLink = destroy->prevPrimitiveLink;
		if (nextPrimitiveLink)
			nextPrimitiveLink->prevPrimitiveLink = prevPrimitiveLink;
		if (prevPrimitiveLink)
			prevPrimitiveLink->nextPrimitiveLink = nextPrimitiveLink;
		else
			destroy->primitive->spatialNodes = nextPrimitiveLink;

		removeNodeFromHash(destroy);

		int hash = destroy->hashId;
		Vector3int32 grid = destroy->gridId;
		int startLevel = destroy->level;
		int sharedCount = 0;
		bool sharedAbove = false;
		for (int level = startLevel; level < spatialHashLevels && !sharedAbove; ++level)
		{
			if (level > startLevel)
			{
				grid.x >>= 1;
				grid.y >>= 1;
				grid.z >>= 1;
				hash = getHash(level, grid);
			}
			for (SpatialNode* node = levels[level][hash].nodes; node; node = node->nextHashLink)
			{
				if (node->gridId == grid)
				{
					if (level != 0)
					{
						sharedAbove = true;
						break;
					}
					++sharedCount;
				}
			}
		}

		if (destroy->level > 0)
		{
			SpatialTreeNode* tree = static_cast<SpatialLevelNode*>(destroy)->treeNode;
			if (--tree->refCount == 0 && tree->childMask == 0)
			{
				releaseTreeNode(tree);
				removeTreeChild(tree->level, tree->gridId);
			}
		}
		else if (sharedCount == 0)
		{
			removeTreeChild(0, destroy->gridId);
		}

		if (destroy->level == 0)
		{
			destroy->nextHashLink = freeNodes;
			--nodesOut;
			freeNodes = destroy;
		}
		else
		{
			destroy->nextHashLink = freeNodes2;
			--nodesOut;
			freeNodes2 = destroy;
		}
	}

	// Allocates the bucket tables for each level.
	SpatialHash::SpatialHash(World* world, ContactManager* contactManager)
	    : field0(0),
	      world(world),
	      contactManager(contactManager),
	      freeNodes(0),
	      freeNodes2(0),
	      freeTreeNodes(0),
	      nodesOut(0),
	      maxBucket(0)
	{
		for (int i = 0; i < spatialHashLevels; i++)
		{
			levels[i].resize(0x10000 >> i);
			memset(&levels[i][0], 0, levels[i].size() * sizeof(SpatialBucket));
		}
	}

	// Frees all nodes and tree nodes.
	SpatialHash::~SpatialHash()
	{
		for (int i = 0; i < spatialHashLevels; i++)
		{
			if (levels[i].size())
			{
				for (unsigned int b = 0; b < (unsigned int)(0x10000 >> i); b++)
				{
					unsigned int j = b;
					if (levels[i][b].nodes)
					{
						while (levels[i][b].nodes)
						{
							SpatialNode* node = levels[i][b].nodes;
							levels[i][b].nodes = levels[i][j].nodes->nextHashLink;
							delete node;
							nodesOut--;
						}
					}
					unsigned int k = b;
					if (levels[i][b].treeNodes)
					{
						bool more = true;
						while (more && levels[i][b].treeNodes)
						{
							SpatialTreeNode* node = levels[i][b].treeNodes;
							levels[i][b].treeNodes = levels[i][k].treeNodes->next;
							delete node;
						}
					}
				}
			}
		}
		while (freeNodes)
		{
			SpatialNode* node = freeNodes;
			freeNodes = node->nextHashLink;
			delete node;
		}
		while (freeNodes2)
		{
			SpatialNode* node = freeNodes2;
			freeNodes2 = node->nextHashLink;
			delete node;
		}
		while (freeTreeNodes)
		{
			SpatialTreeNode* node = freeTreeNodes;
			freeTreeNodes = node->next;
			delete node;
		}
	}

	// Finds the tree node for a grid cell in a bucket.
	SpatialTreeNode* SpatialHash::findTreeNode(int level, int hash, const Vector3int32& grid)
	{
		SpatialTreeNode* node = levels[level][hash].treeNodes;
		while (node)
		{
			if (node->gridId == grid)
				return node;
			node = node->next;
		}
		return NULL;
	}

	// Inserts a primitive into a cell and pairs it with others there.
	void SpatialHash::addNode(int level, Primitive* p, const Vector3int32& grid)
	{
		int hash = getHash(level, grid);

		++nodesOut;
		SpatialNode* node = newNode(level, hash, grid);

		node->primitive = p;
		node->gridId = grid;
		node->hashId = hash;

		SpatialNode* oldNodes = p->spatialNodes;
		p->spatialNodes = node;
		node->nextPrimitiveLink = oldNodes;
		node->prevPrimitiveLink = NULL;
		if (oldNodes)
			oldNodes->prevPrimitiveLink = node;

		SpatialNode* linkedNode = levels[level][hash].nodes;
		node->nextHashLink = linkedNode;
		levels[level][hash].nodes = node;

		int numNodes = 1;
		Vector3int32 levelGrid = grid;
		int childHash = -1;
		bool linkTree = true;

		for (int i = level; i < spatialHashLevels; i++)
		{
			if (i > level)
			{
				levelGrid.x >>= 1;
				levelGrid.y >>= 1;
				levelGrid.z >>= 1;
				hash = getHash(i, levelGrid);
				linkedNode = levels[i][hash].nodes;
			}

			for (; linkedNode; linkedNode = linkedNode->nextHashLink)
			{
				++numNodes;

				Primitive* linkedP = linkedNode->primitive;
				if (linkedP != p && linkedNode->gridId == levelGrid)
				{
					if (!Primitive::getContact(p, linkedP))
						contactManager->onNewPair(p, linkedP);
				}
			}

			if (i > level && linkTree)
			{
				SpatialTreeNode* tree = findTreeNode(i, hash, levelGrid);
				if (!tree)
					tree = newTreeNode(i, hash, levelGrid);

				int shift = i - level - 1;
				int child = ((grid.x >> shift) & 1) + 2 * (((grid.y >> shift) & 1) + 2 * ((grid.z >> shift) & 1));
				if (tree->childMask & (unsigned char)(1 << child))
				{
					linkTree = false;
				}
				else
				{
					tree->childMask |= (unsigned char)(1 << child);
					tree->children[child] = (unsigned short)childHash;
				}
			}
			childHash = hash;
		}

		if (node->level > 0)
			addTreePairs(static_cast<SpatialLevelNode*>(node)->treeNode, p);

		maxBucket = std::max(maxBucket, numNodes);
	}

	// Takes a hash node from the free list or allocates one and sets its cell.
	// INFERRED name.
	SpatialNode* SpatialHash::newNode(int level, int hash, const Vector3int32& grid)
	{
		if (level == 0)
		{
			if (freeNodes)
			{
				SpatialNode* node = freeNodes;
				freeNodes = node->nextHashLink;
				node->hashId = hash;
				node->gridId = grid;
				return node;
			}
			return new SpatialNode();
		}

		SpatialLevelNode* node;
		if (freeNodes2)
		{
			node = static_cast<SpatialLevelNode*>(freeNodes2);
			freeNodes2 = node->nextHashLink;
			node->level = (unsigned short)level;
		}
		else
		{
			node = new SpatialLevelNode((unsigned short)level);
		}

		node->hashId = hash;
		node->gridId = grid;
		node->treeNode = findTreeNode(level, hash, grid);
		if (!node->treeNode)
			node->treeNode = newTreeNode(level, hash, grid);
		node->treeNode->refCount++;
		return node;
	}

	// Descends the spatial tree and reports new contact pairs with primitives in occupied child cells.
	// INFERRED name.
	void SpatialHash::addTreePairs(SpatialTreeNode* tree, Primitive* p)
	{
		Vector3int32 base(tree->gridId.x * 2, tree->gridId.y * 2, tree->gridId.z * 2);
		for (int child = 0; child < 8; child++)
		{
			if (tree->childMask & (unsigned char)(1 << child))
			{
				Vector3int32 grid;
				grid.x = base.x + (child & 1);
				grid.y = base.y + ((child >> 1) & 1);
				grid.z = base.z + ((child >> 2) & 1);
				for (SpatialNode* node = levels[tree->level - 1][tree->children[child]].nodes; node;
				    node = node->nextHashLink)
				{
					Primitive* other = node->primitive;
					if (other != p && node->gridId == grid)
					{
						if (!Primitive::getContact(p, other))
							contactManager->onNewPair(p, other);
					}
				}
				if (tree->level > 1)
				{
					SpatialTreeNode* childTree = findTreeNode(tree->level - 1, tree->children[child], grid);
					addTreePairs(childTree, p);
				}
			}
		}
	}

	std::pair<Vector3int32, Vector3int32> __cdecl cellRangeAtLevel(
	    int fromLevel, int toLevel, const std::pair<Vector3int32, Vector3int32>& source);
}

bool __cdecl intersects(const RBX::Vector3int32* a, const RBX::Vector3int32* b);

namespace RBX
{
	// max) directly, otherwise the box of the lower-level primitive is shifted up to the higher level first. INFERRED:
	bool SpatialHash::shareCommonGrid(Primitive* me, Primitive* other)
	{
		if (!me->spatialNodes || !other->spatialNodes)
			return false;

		int meLevel = me->spatialNodes->level;
		int otherLevel = other->spatialNodes->level;

		if (meLevel == otherLevel)
			return intersects(&me->oldSpatialMin, &other->oldSpatialMin);

		Primitive* high = meLevel > otherLevel ? me : other;
		if (high != me)
			other = me;
		Primitive* low = other;

		std::pair<Vector3int32, Vector3int32> lowBox = cellRangeAtLevel(low->spatialNodes->level, high->spatialNodes->level,
		    *reinterpret_cast<const std::pair<Vector3int32, Vector3int32>*>(&low->oldSpatialMin));

		return intersects(&high->oldSpatialMin, &lowBox.first);
	}

	// Places a new primitive in every cell its bounds cover.
	void SpatialHash::onPrimitiveAdded(Primitive* p)
	{
		Vector3int32 newMin;
		Vector3int32 newMax;
		int level;
		computeCellBounds(level, p, p->getFastFuzzyExtents(), newMin, newMax);

		p->oldSpatialMin = newMin;
		p->oldSpatialMax = newMax;

		for (int i = newMin.x; i <= newMax.x; i++)
		{
			for (int j = newMin.y; j <= newMax.y; j++)
			{
				for (int k = newMin.z; k <= newMax.z; k++)
					addNode(level, p, Vector3int32(i, j, k));
			}
		}
	}

	void SpatialHash::onPrimitivesExtentsChanged(const G3D::Array<Primitive*>& primitives)
	{
		for (int i = 0; i < primitives.size(); i++)
			onPrimitiveExtentsChanged(primitives[i], primitives[i]->fuzzyExtents);
	}

	// Updates the cells when a primitive's bounds move.
	void SpatialHash::onPrimitiveExtentsChanged(Primitive* p, const Extents& fuzzyExtents)
	{
		int level = p->spatialNodes->level;
		Vector3int32 newMin;
		Vector3int32 newMax;
		computeMinMax(level, fuzzyExtents, newMin, newMax);
		if (newMin != p->oldSpatialMin || newMax != p->oldSpatialMax)
		{
			SpatialBox oldBox = *reinterpret_cast<const SpatialBox*>(&p->oldSpatialMin);
			p->oldSpatialMin = newMin;
			p->oldSpatialMax = newMax;
			const SpatialBox& newBox = *reinterpret_cast<const SpatialBox*>(&p->oldSpatialMin);
			if (oldBox.overlapsOrTouches(newBox))
			{
				SpatialBox unionBox = SpatialBox::unionOf(oldBox, newBox);
				changeMinMax(level, p, unionBox, oldBox, newBox);
				releaseUnsharedContacts(p);
			}
			else
			{
				changeMinMax(level, p, oldBox, oldBox, newBox);
				releaseUnsharedContacts(p);
				changeMinMax(level, p, newBox, oldBox, newBox);
			}
		}
	}

	int spatialHashAnchoredSize =
	    32; // 009625b4 INFERRED name

	// Picks the hash level so a primitive covers few enough cells.
	void computeCellBounds(int& level, Primitive* prim, const Extents& extents, Vector3int32& lo, Vector3int32& hi)
	{
		for (level = 0; SpatialHash::computeMinMax(level, extents, lo, hi),
		    (hi.x - lo.x + 1) * (hi.y - lo.y + 1) * (hi.z - lo.z + 1) > 100;)
		{
			int current = level;
			if (current >= spatialHashLevels - 1)
				break;
			if (prim->getAnchor() && (float)(SpatialHash::gridSize << current) == (float)spatialHashAnchoredSize)
				break;
			level = current + 1;
		}
	}

	// Adds and removes nodes for the cells that differ between old and new boxes.
	void SpatialHash::changeMinMax(
	    int level, Primitive* p, const SpatialBox& change, const SpatialBox& oldBox, const SpatialBox& newBox)
	{
		for (int i = change.low.x; i <= change.high.x; ++i)
		{
			for (int j = change.low.y; j <= change.high.y; ++j)
			{
				for (int k = change.low.z; k <= change.high.z; ++k)
				{
					Vector3int32 grid(i, j, k);
					bool inNew = newBox.contains(grid);
					bool inOld = oldBox.contains(grid);
					if (inNew)
					{
						if (!inOld)
							addNode(level, p, grid);
					}
					else if (inOld)
					{
						destroyNode(findNode(p, grid));
					}
				}
			}
		}
	}

	// Removes a primitive's nodes and releases its contacts.
	void SpatialHash::onPrimitiveRemoved(Primitive* p)
	{
		while (p->spatialNodes != NULL)
			destroyNode(p->spatialNodes);

		// The box becomes empty and every pair the primitive still has is released.
		p->oldSpatialMin = Vector3int32(0x7fffffff, 0x7fffffff, 0x7fffffff);
		p->oldSpatialMax = Vector3int32(-0x7fffffff, -0x7fffffff, -0x7fffffff);

		extraNodes.clear();
		Contact* contact = p->getFirstContact();
		while (contact)
		{
			Primitive* other = contact->otherPrimitive(p);
			contact = p->getNextContact(contact);
			extraNodes.append(other);
		}
		for (int i = 0; i < extraNodes.size(); ++i)
			contactManager->onReleasePair(p, extraNodes[i]);
	}

	// Collects the primitives in one cell.
	void SpatialHash::getPrimitivesAtGrid(int level, const Vector3int32& grid, G3D::Array<Primitive*>& found)
	{
		int hash = getHash(level, grid);
		SpatialNode* node = levels[level][hash].nodes;
		while (node)
		{
			if (node->gridId == grid)
				found.append(node->primitive);
			node = node->nextHashLink;
		}
	}

	// Collects the primitives in the matching cell at every level.
	void SpatialHash::getPrimitivesAtAllLevels(const Vector3int32& grid, G3D::Array<Primitive*>& found)
	{
		Vector3int32 levelGrid = grid;
		for (int level = 0; level < spatialHashLevels; ++level)
		{
			getPrimitivesAtGrid(level, levelGrid, found);
			levelGrid.x >>= 1;
			levelGrid.y >>= 1;
			levelGrid.z >>= 1;
		}
	}

	Vector3int32 floorCells(const G3D::Vector3& v);

	Vector3int32 SpatialHash::realToHashGrid(int level, const G3D::Vector3& realPoint)
	{
		return floorCells(realPoint * (1.0f / (gridSize << level)));
	}

	static inline float hashGridSize(int level) { return float(SpatialHash::gridSize << level); }
	static inline G3D::Vector3 hashGridToReal(int level, const G3D::Vector3& p) { return p * hashGridSize(level); }

	Extents SpatialHash::hashGridToRealExtents(int level, const G3D::Vector3& hashGrid)
	{
		return Extents(hashGridToReal(level, hashGrid), hashGridToReal(level, hashGrid + G3D::Vector3(1, 1, 1)));
	}

	Vector3int32 SpatialHash::realToHashGrid(const G3D::Vector3& realPoint)
	{
		return realToHashGrid(0, realPoint);
	}

	Extents SpatialHash::hashGridToRealExtents(const G3D::Vector3& hashGrid)
	{
		return hashGridToRealExtents(0, hashGrid);
	}

	Edge::Edge(Primitive* prim0, Primitive* prim1)
	    : edgeState(Sim::UNDEFINED),
	      prim0(prim0),
	      prim1(prim1),
	      index0(-1),
	      index1(-1),
	      inEdgeList(false)
	{
	}

	// Sets one of the edge's two primitives.
	void Edge::setPrimitive(int i, Primitive* p)
	{
		if (i == 0)
			prim0 = p;
		else
			prim1 = p;
	}

	// Unlinks a tree node and returns it to the free list.
	void SpatialHash::releaseTreeNode(SpatialTreeNode* node)
	{
		SpatialTreeNode** link = &levels[node->level][node->hashId].treeNodes;
		while (*link != node)
			link = &(*link)->next;
		*link = node->next;
		node->next = freeTreeNodes;
		freeTreeNodes = node;
	}

	// Unlinks a node from its bucket chain.
	void SpatialHash::removeNodeFromHash(SpatialNode* remove)
	{
		SpatialNode** link = &levels[remove->level][remove->hashId].nodes;
		while (*link != remove)
			link = &(*link)->nextHashLink;
		*link = remove->nextHashLink;
	}

	// Finds a primitive's node for a given cell.
	SpatialNode* SpatialHash::findNode(Primitive* p, const Vector3int32& grid)
	{
		int level = p->spatialNodes->level;
		int hash = getHash(level, grid);
		SpatialNode* result = levels[level][hash].nodes;
		while (result->primitive != p || result->gridId != grid)
		{
			result = result->nextHashLink;
			if (!result)
				break;
		}
		return result;
	}

	static Vector3int32 vmin(const Vector3int32& a, const Vector3int32& b)
	{
		return Vector3int32(std::min(b.x, a.x), std::min(b.y, a.y), std::min(b.z, a.z));
	}

	static Vector3int32 vmax(const Vector3int32& a, const Vector3int32& b)
	{
		return Vector3int32(std::max(b.x, a.x), std::max(b.y, a.y), std::max(b.z, a.z));
	}

	SpatialBox SpatialBox::unionOf(const SpatialBox& a, const SpatialBox& b)
	{
		return SpatialBox(vmin(a.low, b.low), vmax(a.high, b.high));
	}

	// The cell index of a scaled point: the floor of each component, z evaluated first.
	// INFERRED name.
	Vector3int32 floorCells(const G3D::Vector3& v)
	{
		return Vector3int32(G3D::iRound(std::floor(v.x)), G3D::iRound(std::floor(v.y)), G3D::iRound(std::floor(v.z)));
	}

	void __cdecl SpatialHash::computeMinMax(int level, const Extents& extents, Vector3int32& min, Vector3int32& max)
	{
		min = realToHashGrid(level, extents.min());
		max = realToHashGrid(level, extents.max());
	}

	// INFERRED: scalar analog of sub_00659460's per-axis math; the caller (ExSpatialHash::computeMinMax) has no recovered source.
	int exToGrid(float value, int level)
	{
		double scale = 1.0 / (double)(SpatialHash::gridSize << level);
		return (int)floor((float)(value * scale));
	}

	// Advances to the next grid cell along a ray.
	bool SpatialHash::getNextGrid(Vector3int32& grid, const G3D::Ray& unitRay, float maxDistance)
	{
		int low[3];
		int high[3];
		for (int a = 0; a < 3; a++)
		{
			low[a] = unitRay.direction[a] < 0.0f ? -1 : 0;
			high[a] = unitRay.direction[a] > 0.0f ? 1 : 0;
		}

		G3D::Vector3 gridF((float)grid.x, (float)grid.y, (float)grid.z);
		float maxCheck = maxDistance + 2.0f * (float)gridSize;
		float maxDistanceSquared = maxCheck * maxCheck;

		for (int nz = 1; nz <= 3; nz++)
			for (int i = low[0]; i <= high[0]; i++)
				for (int j = low[1]; j <= high[1]; j++)
					for (int k = low[2]; k <= high[2]; k++)
						if (abs(i) + abs(j) + abs(k) == nz)
						{
							G3D::Vector3 offset((float)i, (float)j, (float)k);
							Extents extents = hashGridToRealExtents(0, gridF + offset);
							G3D::AABox box(extents.min(), extents.max());
							G3D::Vector3 location;
							if (G3D::CollisionDetection::collisionLocationForMovingPointFixedAABox(
							        unitRay.origin, unitRay.direction, box, location))
								if ((location - unitRay.origin).squaredLength() < maxDistanceSquared)
								{
									grid = floorCells(gridF + offset);
									return true;
								}
						}
		return false;
	}

	void SpatialHash::onAllPrimitivesMoved() {}

	// Takes a tree node from the free list or allocates one.
	SpatialTreeNode* SpatialHash::newTreeNode(int level, int hash, const Vector3int32& grid)
	{
		SpatialTreeNode* node = freeTreeNodes;
		if (node)
		{
			freeTreeNodes = node->next;
			node->reset();
		}
		else
		{
			node = new SpatialTreeNode();
			++field0;
		}
		node->refCount = 0;
		node->level = (unsigned short)level;
		node->hashId = hash;
		node->gridId = grid;
		node->next = levels[level][hash].treeNodes;
		levels[level][hash].treeNodes = node;
		return node;
	}

	// Collects the primitives in all cells overlapping a box.
	void SpatialHash::getPrimitivesTouchingExtents(
	    const Extents& extents, const Primitive* ignore, G3D::Array<Primitive*>& found)
	{
		Vector3int32 min;
		Vector3int32 max;
		G3D::Array<Primitive*> inCell;
		for (int level = 0; level < spatialHashLevels; ++level)
		{
			if (levels[level].size() == 0)
				continue;
			computeMinMax(level, extents, min, max);
			for (int x = min.x; x <= max.x; ++x)
			{
				for (int y = min.y; y <= max.y; ++y)
				{
					for (int z = min.z; z <= max.z; ++z)
					{
						inCell.resize(0, false);
						getPrimitivesAtGrid(level, Vector3int32(x, y, z), inCell);
						for (int i = 0; i < inCell.size(); ++i)
						{
							Primitive* p = inCell[i];
							if (p == ignore || found.contains(p))
								continue;
							const Extents& bounds = p->getFastFuzzyExtents();
							if (extents.min().x > bounds.max().x || extents.min().y > bounds.max().y ||
							    extents.min().z > bounds.max().z || extents.max().y < bounds.min().y ||
							    extents.max().x < bounds.min().x || extents.max().z < bounds.min().z)
								continue;
							found.append(p);
						}
					}
				}
			}
		}
	}

	// Converts a cell range from one level to a coarser one.
	std::pair<Vector3int32, Vector3int32> __cdecl cellRangeAtLevel(
	    int fromLevel, int toLevel, const std::pair<Vector3int32, Vector3int32>& source)
	{
		int shift = toLevel - fromLevel;

		Vector3int32 second;
		second.x = source.second.x >> shift;
		second.y = source.second.y >> shift;
		second.z = source.second.z >> shift;

		Vector3int32 first;
		first.x = source.first.x >> shift;
		first.y = source.first.y >> shift;
		first.z = source.first.z >> shift;

		return std::pair<Vector3int32, Vector3int32>(first, second);
	}

	// Removes a child from parent tree nodes when a cell empties.
	void SpatialHash::removeTreeChild(int level, const Vector3int32& grid)
		{
			for (int i = level + 1; i < spatialHashLevels; i++)
			{
				int shift = i - level;
				Vector3int32 parentGrid(grid.x >> shift, grid.y >> shift, grid.z >> shift);
				SpatialTreeNode* tree = findTreeNode(i, getHash(i, parentGrid), parentGrid);

				int child =
				    ((grid.x >> (shift - 1)) & 1) + ((grid.y >> (shift - 1)) & 1) * 2 + ((grid.z >> (shift - 1)) & 1) * 4;
				tree->childMask &= ~(1 << child);
				tree->children[child] = 0xffff;

				if (tree->refCount != 0 || tree->childMask != 0)
					break;

				releaseTreeNode(tree);
			}
		}
}

// Returns true if two integer boxes overlap.
bool __cdecl intersects(const RBX::Vector3int32* a, const RBX::Vector3int32* b)
{
	if (a[0].x <= b[1].x && a[0].y <= b[1].y && a[0].z <= b[1].z && a[1].y >= b[0].y && a[1].x >= b[0].x &&
	    a[1].z >= b[0].z)
		return true;
	return false;
}

// INFERRED: free helper, cell index of a point at a hash level: 006594b0 (94 B, cdecl,

namespace RBX
{
	// Returns the area of a part's largest face.
	float getPrimitiveSize(const Primitive* p)
	{
		const G3D::Vector3& size = p->getGeometry()->getGridSize();

		float area;
		float other;

		if (size.x < size.y)
		{
			if (size.x < size.z)
			{
				area = size.z * size.y;
				goto haveArea;
			}

			other = size.y;
		}
		else
		{
			other = size.y < size.z ? size.z : size.y;
		}

		area = other * size.x;

	haveArea:;

		float gridArea = floor(area);

		return (float)(G3D::iRound(gridArea) * (unsigned __int64)p->getSizeMultiplier());
	}

	// Compares two joints by their parts' GUIDs.
	int biggerJointGuid(const Joint* j0, const Joint* j1)
	{
		const Guid* guid0 = &j0->getPrimitive(0)->getGuid();
		const Guid* other0 = &j1->getPrimitive(0)->getGuid();
		const Guid* guid1 = j0->getPrimitive(1) != NULL ? &j0->getPrimitive(1)->getGuid() : NULL;
		const Guid* other1 = j1->getPrimitive(1) != NULL ? &j1->getPrimitive(1)->getGuid() : NULL;

		return Guid::compare(guid0, guid1, other0, other1);
	}

	// Compares two joints by the size of their largest parts.
	int biggerJointSize(const Joint* j0, const Joint* j1)
	{
		float size0 = getPrimitiveSize(j0->getPrimitive(0));

		if (j0->getPrimitive(1) != NULL)
		{
			size0 = G3D::max(size0, getPrimitiveSize(j0->getPrimitive(1)));
		}

		float size1 = getPrimitiveSize(j1->getPrimitive(0));

		if (j1->getPrimitive(1) != NULL)
		{
			size1 = G3D::max(size1, getPrimitiveSize(j1->getPrimitive(1)));
		}

		if (size1 < size0)
		{
			return 1;
		}

		if (size0 < size1)
		{
			return -1;
		}

		return 0;
	}

	// Orders joints by type, then part size, then GUID.
	bool JointSort::lighterJoint(const Joint* j0, const Joint* j1)
	{
		if (j0 == j1)
		{
			return false;
		}

		Joint::JointType type0 = j0->getJointType();
		Joint::JointType type1 = j1->getJointType();

		if (type0 != type1)
		{
			return type0 < type1;
		}

		int bigger = biggerJointSize(j0, j1);

		if (bigger == 1)
		{
			return true;
		}

		if (bigger == -1)
		{
			return false;
		}

		bigger = biggerJointGuid(j0, j1);

		if (bigger == 1)
		{
			return true;
		}

		if (bigger == -1)
		{
			return false;
		}

		return j0 < j1;
	}

	// Returns the other primitive of p's lightest upstream joint, or NULL.
	Primitive* TreeStage::ascend(int side, Primitive* p, Joint*& lightest, int& lightestSide)
	{
		for (Joint* j = p->getFirstJoint(); j; j = p->getNextJoint(j))
		{
			if (j->getActive())
			{
				Primitive* other = (p == j->getPrimitive(0)) ? j->getPrimitive(1) : j->getPrimitive(0);
				if (p == Primitive::downstreamPrimitive(j))
				{
					if (!lightest || JointSort::lighterJoint(lightest, j))
					{
						lightest = j;
						lightestSide = side;
					}
					return other;
				}
			}
		}
		return 0;
	}

	// INFERRED: rsHash (name for 00669f10 chosen from the function's behavior): seed 0xf8c9, multiplier 0x5c6b7.

	// Folds bytes into a running RS string hash.
	void rsHash(unsigned int* hash, const unsigned char* data, unsigned int length)
	{
		unsigned int a = 63689;
		for (unsigned int i = 0; i < length; ++i)
		{
			*hash = *hash * a + data[i];
			a *= 378551;
		}
		*hash &= 0x7fffffff;
	}

	IStage::StageType TreeStage::getStageType()
	{
		return TREE_STAGE;
	}

	void TreeStage::onPrimitiveAdded(Primitive* p)
	{
		p->putInStage(this);
	}

	void TreeStage::onPrimitiveRemoving(Primitive* p)
	{
		p->removeFromStage(this);
	}

	// Returns max tree depth, or asks the next stage for other metrics.
	int TreeStage::getMetric(MetricType metricType)
	{
		if (metricType != MAX_TREE_DEPTH)
			return static_cast<IWorldStage*>(getDownstream())->getMetric(metricType);
		return maxTreeDepth;
	}

	// Marks the assemblies on both sides of a joint as needing rebuild.
	void TreeStage::dirtyAssemblies(Joint* j)
	{
		for (int i = 0; i < 2; ++i)
		{
			if (Primitive* p = j->getPrimitive(i))
			{
				if (Assembly* a = p->getAssembly())
					dirtyAssembly(a);
			}
		}
	}

	TreeStage::~TreeStage() {}

	void TreeStage::stepWorld(int worldStepId, int uiStepId, bool throttling, bool moveBodiesTest)
	{
		process();
		IStage::stepWorld(worldStepId, uiStepId, throttling, moveBodiesTest);
	}

	class Joint* __cdecl getJoint(class Primitive* p, enum Joint::JointType jointType)
	{
		for (class Joint* j = p->getFirstJoint(); j; j = p->getNextJoint(j))
		{
			if (j->getJointType() == jointType)
				return j;
		}
		return 0;
	}

	// Returns the RS hash of a string.
	unsigned int stringHash(const std::string& s)
	{
		unsigned int length = s.size();
		const unsigned char* data = reinterpret_cast<const unsigned char*>(s.c_str());
		unsigned int hash = 0;
		rsHash(&hash, data, length);
		return hash;
	}

	// Assembly is the never-constructed Clump view.
	Assembly* TreeStage::createAssembly(Primitive* p)
	{
		return static_cast<Assembly*>(new Clump(p));
	}

	// Walks two primitives up to their common ancestor, tracking the lightest joint on the way.
	void TreeStage::reconcile(
	    Primitive* left, Primitive* right, int leftDepth, int rightDepth, Joint*& lightest, int& lightestSide)
	{
		if (leftDepth != rightDepth)
		{
			if (leftDepth > rightDepth)
				reconcile(ascend(0, left, lightest, lightestSide), right, leftDepth - 1, rightDepth, lightest, lightestSide);
			else
				reconcile(left, ascend(1, right, lightest, lightestSide), leftDepth, rightDepth - 1, lightest, lightestSide);
		}
		else if (left != right)
		{
			Primitive* nextLeft = left ? ascend(0, left, lightest, lightestSide) : 0;
			Primitive* nextRight = right ? ascend(1, right, lightest, lightestSide) : 0;
			reconcile(nextLeft, nextRight, leftDepth - 1, rightDepth - 1, lightest, lightestSide);
		}
	}

	// Tells downstream stages the assembly is being removed and marks it dirty.
	void TreeStage::dirtyAssemblyAndRemove(Assembly* a)
	{
		if (a->inPipeline() && a->downstreamOfStage(this))
		{
			static_cast<AssemblyStage*>(getDownstream())->onAssemblyRemoving(a);
			dirtyAssembly(a);
		}
	}

	// Drops an assembly from the dirty set and from the pipeline.
	void TreeStage::eraseDirtyAssembly(Assembly* a)
	{
		assemblies.erase(a);
		if (a->inPipeline())
		{
			if (a->downstreamOfStage(this))
				static_cast<AssemblyStage*>(getDownstream())->onAssemblyRemoving(a);
			a->removeFromPipeline(this);
		}
	}

	// Removes an assembly from the stage and deletes it.
	void TreeStage::eraseDirtyAssemblyAndDelete(Assembly* a)
	{
		eraseDirtyAssembly(a);
		delete a;
	}

	// Moves an assembly into or out of the downstream stage according to whether it is anchored.
	void TreeStage::cleanAssembly(Assembly* a)
	{
		if (!a->inPipeline())
			a->putInStage(this);
		bool deeper = a->downstreamOfStage(this);
		bool wantDownstream = !a->getAnchored();
		if (deeper != wantDownstream)
		{
			if (wantDownstream)
				static_cast<AssemblyStage*>(getDownstream())->onAssemblyAdded(a);
			else
				static_cast<AssemblyStage*>(getDownstream())->onAssemblyRemoving(a);
		}
		else if (deeper)
			static_cast<AssemblyStage*>(getDownstream())->wakeAssembly(a);
	}

	// Adds or removes an edge downstream depending on whether it connects two movable assemblies.
	void TreeStage::cleanEdge(Edge* e)
	{
		Assembly* a0 = e->getPrimitive(0)->getAssemblyNoCheck();
		Assembly* a1 = e->getPrimitive(1)->getAssemblyNoCheck();
		bool deeper = e->downstreamOfStage(this);
		bool wantDownstream = a0 != a1 && (!a0->getAnchored() || !a1->getAnchored());
		if (deeper != wantDownstream)
		{
			if (deeper)
				static_cast<AssemblyStage*>(getDownstream())->onEdgeRemoving(e);
			else
				static_cast<AssemblyStage*>(getDownstream())->onEdgeAdded(e);
		}
	}

	// Recursively collects the primitives downstream of this one in the joint tree.
	void TreeStage::collectTopJoints(Primitive* p, std::set<Primitive*>* out)
	{
		for (Joint* j = p->getFirstJoint(); j; j = p->getNextJoint(j))
		{
			if (j->getActive() && static_cast<Edge*>(j)->getEdgeType() == Edge::JOINT &&
			    j->getJointType() >= Joint::ANCHOR_JOINT)
			{
				Primitive* other = j->getPrimitive(0);
				if (p == other)
					other = j->getPrimitive(1);
				Primitive* value = other;
				if (other == Primitive::downstreamPrimitive(j))
				{
					out->insert(value);
					collectTopJoints(other, out);
				}
			}
		}
	}

	// Returns an edge's joint type, or none for contacts.
	static Joint::JointType jointTypeOf(Edge* e)
	{
		if (e->getEdgeType() == Edge::JOINT)
			return static_cast<Joint*>(e)->getJointType();
		return Joint::NO_JOINT;
	}

	// Inserts a joint into the spanning tree if it beats the lightest joint on the existing path.
	void TreeStage::addJointEdge(Joint* j)
	{
		Primitive* p0 = j->getPrimitive(0);
		Primitive* p1 = j->getPrimitive(1);

		// INFERRED: the outputs share one local; as separate variables the joint would take the argument's stack slot.
		struct
		{
			Joint* joint;
			int side;
		} lightest;

		lightest.side = 0;
		lightest.joint = 0;
		int depth0 = p0 ? p0->getBodyDepth() : 0;
		int depth1 = p1 ? p1->getBodyDepth() : 0;
		reconcile(p0, p1, depth0, depth1, lightest.joint, lightest.side);
		if (!lightest.joint || JointSort::lighterJoint(j, lightest.joint))
		{
			replaceLightest(lightest.joint, j, j->getPrimitive((lightest.side + 1) % 2));
			dirty = true;
		}
	}

	// Handles a new edge, routing tree joints and ordinary edges differently.
	void TreeStage::onEdgeAdded(Edge* e)
	{
		jointTypeOf(e);
		Primitive::insertEdge(e);
		e->putInStage(this);
		if (jointTypeOf(e) >= Joint::ANCHOR_JOINT)
			addJointEdge(static_cast<Joint*>(e));
		else
			addPendingEdge(e);
	}

	TreeStage::TreeStage(IStage* upstream, World* world)
	    : IWorldStage(upstream, new AssemblyStage(this, world), world),
	      maxTreeDepth(0),
	      dirty(false)
	{
	}

	// Queues an edge for cleaning while the tree is dirty, otherwise cleans it now.
	void TreeStage::addPendingEdge(Edge* e)
	{
		if (dirty)
		{
			bool inList = e->getInEdgeList();
			Edge* value = e;
			if (!inList)
			{
				edges.insert(value);
				dirty = true;
				e->setInEdgeList(true);
			}
		}
		else
		{
			cleanEdge(e);
		}
	}

	// Attaches the primitive across a tree joint to the right clump or assembly for the joint type.
	void TreeStage::processEdge(Edge* e, Primitive* from)
	{
		Primitive* other = e->getPrimitive(0);
		if (from == other)
			other = e->getPrimitive(1);
		Assembly* a = static_cast<Assembly*>(other->getClump());
		bool isRoot = a && a->getRootPrimitive() == other;
		if (e->getEdgeType() == Edge::JOINT)
		{
			Joint::JointType type = static_cast<Joint*>(e)->getJointType();
			if (type == Joint::WELD_JOINT || type == Joint::SNAP_JOINT)
			{
				if (a == from->getClump() && other->getBody()->getParent() == from->getBody() &&
				    !other->getBody()->getLink())
				{
					Clump::updateRigidChild(from, static_cast<Joint*>(e), other);
					return;
				}
				if (a)
				{
					if (isRoot)
						eraseDirtyAssemblyAndDelete(a);
					else
					{
						dirtyAssemblyAndRemove(a->getAssembly());
						a->removePrimitive(other);
					}
				}
				dirtyAssemblyAndRemove(from->getAssembly());
				Clump::addRigidChild(from, static_cast<Joint*>(e), other);
				return;
			}
		}
		if (isRoot)
		{
			dirtyAssemblyAndRemove(a->getAssembly());
			other->getBody()->setParent(NULL);
			a->setParent(NULL);
		}
		else
		{
			if (a)
			{
				dirtyAssemblyAndRemove(a->getAssembly());
				a->removePrimitive(other);
			}
			a = createAssembly(other);
		}
		if (e->getEdgeType() == Edge::JOINT && static_cast<Joint*>(e)->getJointType() == Joint::MOTOR_JOINT)
		{
			dirtyAssemblyAndRemove(from->getAssembly());
			eraseDirtyAssembly(a);
			Assembly::addMotorChild(from, static_cast<MotorJoint*>(static_cast<Joint*>(e)), other);
			return;
		}
		Joint::JointType type = static_cast<Joint*>(e)->getJointType();
		if (type == Joint::FREE_JOINT || type == Joint::ANCHOR_JOINT)
			dirtyAssembly(a);
	}

	// Depth-first walk of the joint tree, rebuilding assemblies and queuing the other edges.
	void TreeStage::walkEdges(Edge* e, Primitive* from, int depth)
	{
		maxTreeDepth = std::max(maxTreeDepth, depth);
		processEdge(e, from);
		Primitive* p = e->otherPrimitive(from);
		for (Edge* next = p->getFirstEdge(); next; next = p->getNextEdge(next))
		{
			if (next->getEdgeType() == Edge::JOINT && static_cast<Joint*>(next)->getJointType() >= Joint::ANCHOR_JOINT)
			{
				if (static_cast<Joint*>(next)->getActive())
				{
					Primitive* other = next->getPrimitive(0);
					if (p == other)
						other = next->getPrimitive(1);
					if (other && other != from)
						walkEdges(next, p, depth + 1);
				}
			}
			else
			{
				Edge* value = next;
				if (!next->getInEdgeList())
				{
					edges.insert(value);
					dirty = true;
					next->setInEdgeList(true);
				}
			}
		}
	}

	void TreeStage::replaceLightest(Joint* oldJoint, Joint* newJoint, Primitive* p)
	{
		if (oldJoint)
		{
			dirtyAssemblies(oldJoint);
			oldJoint->setActive(false);
			if (!newJoint)
			{
				eraseDirtyAssemblyAndDelete(static_cast<Assembly*>(oldJoint->getPrimitive(0)->getClump()));
				return;
			}
		}
		if (newJoint)
		{
			dirtyAssemblies(newJoint);
			newJoint->setActive(true);
			walkEdges(newJoint, p, 0);
		}
	}

	// The iterator is declared before the loop and assigned: a for-init declaration compiles differently.
	Joint* TreeStage::findLightestDownstream(Primitive* p, Primitive*& lightestOther)
	{
		std::set<Primitive*> reachable;
		reachable.insert(p);
		collectTopJoints(p, &reachable);
		Joint* lightest = 0;
		std::set<Primitive*>::iterator it;
		for (it = reachable.begin(); it != reachable.end(); ++it)
		{
			Primitive* q = *it;
			for (Joint* j = q->getFirstJoint(); j; j = q->getNextJoint(j))
			{
				if (!j->getActive() && static_cast<Edge*>(j)->getEdgeType() == Edge::JOINT &&
				    j->getJointType() >= Joint::ANCHOR_JOINT)
				{
					Primitive* other = j->otherPrimitive(q);
					if (!other || reachable.find(other) == reachable.end())
					{
						if (!lightest || JointSort::lighterJoint(j, lightest))
						{
							lightest = j;
							lightestOther = other;
						}
					}
				}
			}
		}
		return lightest;
	}

	void TreeStage::process()
	{
		if (dirty)
		{
			std::set<Assembly*>::iterator it;
			for (it = assemblies.begin(); it != assemblies.end(); ++it)
			{
				cleanAssembly(*it);
			}
			assemblies.clear();

			while (edges.size() != 0)
			{
				std::set<Edge*>::iterator e = edges.begin();
				cleanEdge(*e);
				(*e)->setInEdgeList(false);
				edges.erase(e);
			}

			dirty = false;
		}
	}

	// The top primitive is a named local, read before lightestOther is zeroed.
	void TreeStage::onEdgeRemoving(Edge* e)
	{
		if (jointTypeOf(e) >= Joint::ANCHOR_JOINT)
		{
			Joint* j = static_cast<Joint*>(e);
			if (j->getActive())
			{
				Primitive* top = Primitive::downstreamPrimitive(j);
				Primitive* lightestOther = 0;
				Joint* lightest = findLightestDownstream(top, lightestOther);
				replaceLightest(j, lightest, lightestOther);
				dirty = true;
			}
		}
		else
		{
			onEdgeRemovingNonJoint(e);
		}
		e->removeFromStage(this);
		Primitive::removeEdge(e);
	}

	void TreeStage::onEdgeRemovingNonJoint(Edge* e)
	{
		if (e->downstreamOfStage(this))
		{
			static_cast<IWorldStage*>(getDownstream())->onEdgeRemoving(e);
		}
		Edge* value = e;
		if (e->getInEdgeList())
		{
			edges.erase(value);
			e->setInEdgeList(false);
		}
	}

	// Creates a snap joint if studs meet inlets on touching faces.
	SnapJoint* SnapJoint::canBuildJoint(Primitive* p0, Primitive* p1, NormalId nId0, NormalId nId1)
	{
		SurfaceType s0 = p0->getSurfaceType(nId0);
		SurfaceType s1 = p1->getSurfaceType(nId1);
		if (((s0 == STUDS && s1 == INLET) || (s0 == INLET && s1 == STUDS)) &&
		    Joint::canBuildJointTight(p0, p1, nId0, nId1))
		{
			G3D::CoordinateFrame c0;
			G3D::CoordinateFrame c1;
			RigidJoint::faceIdToCoords(p0, p1, nId0, nId1, c0, c1);
			return new SnapJoint(p0, p1, c0, c1);
		}
		return NULL;
	}

	// Creates a weld joint if either touching face has a weld surface.
	WeldJoint* WeldJoint::canBuildJoint(Primitive* p0, Primitive* p1, NormalId nId0, NormalId nId1)
	{
		SurfaceType s0 = p0->getSurfaceType(nId0);
		SurfaceType s1 = p1->getSurfaceType(nId1);
		if ((s0 == WELD || s1 == WELD) && Joint::canBuildJointTight(p0, p1, nId0, nId1))
		{
			G3D::CoordinateFrame c0;
			G3D::CoordinateFrame c1;
			RigidJoint::faceIdToCoords(p0, p1, nId0, nId1, c0, c1);
			return new WeldJoint(p0, p1, c0, c1);
		}
		return NULL;
	}

	// Returns the next edge that connects to a different assembly.
	Edge* EdgeIterator::getNextExternalUtil(Primitive* p, Edge* e)
	{
		while (e != NULL)
		{
			Primitive* other = e->getPrimitive(0);
			if (p == other)
				other = e->getPrimitive(1);

			if (other != NULL && p->getAssemblyNoCheck() != other->getAssemblyNoCheck())
				return e;

			e = p->getNextEdge(e);
		}
		return NULL;
	}

	// True if the joint makes one primitive the tree parent of the other.
	bool PrimIterator::isParent(Primitive* parentCandidate, Primitive* child, Joint* joint, SearchType searchType)
	{
		if (parentCandidate == NULL || child == NULL || !joint->getActive())
			return false;

		bool jointed;
		if (searchType == IN_CLUMP)
			jointed = RigidJoint::isRigidJoint(joint);
		else
			jointed = RigidJoint::isRigidJoint(joint) || MotorJoint::isMotorJoint(joint);

		if (jointed && child->getBody()->getParent() == parentCandidate->getBody())
		{
			bool sameClump = parentCandidate->getClump() == child->getClump();
			return searchType == IN_CLUMP
			           ? sameClump
					   : sameClump || parentCandidate->getAssemblyNoCheck() == child->getAssemblyNoCheck();
		}
		return false;
	}

	// Finds the primitive's parent through its joints.
	Primitive* PrimIterator::findParent(Primitive* p, SearchType searchType)
	{
		Joint* joint = p->getFirstJoint();
		while (joint != NULL)
		{
			Primitive* other = p == joint->getPrimitive(0) ? joint->getPrimitive(1) : joint->getPrimitive(0);
			if (isParent(other, p, joint, searchType))
				return other;

			joint = p->getNextJoint(joint);
		}
		return NULL;
	}

	// Finds the first child through the joints.
	Primitive* PrimIterator::findFirstChild(Primitive* p, SearchType searchType)
	{
		Joint* joint = p->getFirstJoint();
		while (joint != NULL)
		{
			Primitive* other = p == joint->getPrimitive(0) ? joint->getPrimitive(1) : joint->getPrimitive(0);
			if (isParent(p, other, joint, searchType))
				return other;

			joint = p->getNextJoint(joint);
		}
		return NULL;
	}

	// Finds the next sibling of this node or of an ancestor.
	Primitive* PrimIterator::findNextRelative(Primitive* parent, Primitive* p, SearchType searchType)
	{
		if (parent == NULL)
			return NULL;

		Primitive* sibling = findNextSibling(parent, p, searchType);
		if (sibling != NULL)
			return sibling;

		Primitive* grandparent = findParent(parent, searchType);
		return findNextRelative(grandparent, parent, searchType);
	}

	// Advances depth-first through the tree.
	PrimIterator& PrimIterator::operator++()
	{
		SearchType type = searchType;
		Primitive* current = primitive;

		Primitive* next = findFirstChild(current, type);
		if (next == NULL)
		{
			Primitive* parent = findParent(current, type);
			primitive = findNextRelative(parent, current, type);
		}
		else
			primitive = next;

		return *this;
	}

	// Finds the child that follows the given one under the same parent.
	Primitive* PrimIterator::findNextSibling(Primitive* parent, Primitive* child, SearchType searchType)
	{
		Joint* found = NULL;
		Joint* joint = parent->getFirstJoint();
		while (joint)
		{
			Primitive* other = joint->otherPrimitive(parent);
			if (isParent(parent, other, joint, searchType))
			{
				if (other == child)
					found = joint;
				else if (found)
					return other;
			}
			joint = parent->getNextJoint(joint);
		}
		return NULL;
	}

	// Moves on to later primitives until one has an external edge.
	void EdgeIterator::findEdgeOnNextPrimitive()
	{
		while (edge == NULL)
		{
			Primitive* next = *++PrimIterator::begin(primitive, PrimIterator::IN_ASSEMBLY);
			primitive = next;
			if (next == NULL)
				return;

			edge = getNextExternalUtil(next, next->getFirstEdge());
		}
	}

	// Advances to the next external edge.
	EdgeIterator& EdgeIterator::operator++()
	{
		Primitive* current = primitive;
		edge = getNextExternalUtil(current, current->getNextEdge(edge));
		if (edge == NULL)
			findEdgeOnNextPrimitive();
		return *this;
	}

	// Starts iteration at the first external edge of the assembly.
	EdgeIterator EdgeIterator::begin(Primitive* p)
	{
		EdgeIterator answer(p, getNextExternalUtil(p, p->getFirstEdge()));
		if (answer.edge == NULL)
			answer.findEdgeOnNextPrimitive();
		return answer;
	}
}

namespace RBX
{
	double getRealTime();
}

namespace RBX
{
	extern const char sRunService[] = "RunService";

	boost::function0<void> background_function(
	    const boost::function0<void>& threadfunc, const char* name, int priority);

	// Starts the run thread for the data model.
	void RunService::start()
	{
		boost::shared_ptr<DataModel> dataModel = shared_from(dynamic_cast<DataModel*>(getParent()));
		runThread.reset(new boost::thread(
		    background_function(boost::bind(&RunService::runProc, shared_from(this), dataModel), "rbx_runProc", -1)));
	}

	RunService::RunService()
	    : framePeriod(1.0f / 30.0f),
	      runState(RS_NORMAL),
	      elapsedGameTime(0.0),
	      physicsTime(0.0),
	      renderTime(0.0),
	      uiTime(0.0),
	      pendingUiTime(0.0),
	      invalidRunViewCount(0),
	      stopRequested(false)
	{
		setName("Run Service");
		stopwatch.tick();
	}

	RunService::~RunService()
	{
		stopwatch.tock();
	}

	void RunService::enqueueTask(boost::function<void()> task)
	{
		boost::mutex::scoped_lock lock(taskMutex);
		tasks.push_back(task);
	}

	// Runs queued tasks until the queue is empty.
	void RunService::drainTasks()
	{
		while (true)
		{
			boost::function<void()> item;
			{
				boost::mutex::scoped_lock lock(taskMutex);
				if (tasks.empty())
					return;
				item = tasks.front();
				tasks.pop_front();
			}
			try
			{
				item();
			}
			catch (std::exception& e)
			{
				StandardOut::singleton()->print(MESSAGE_ERROR, "%s", e.what());
			}
		}
	}

	// Asks the run thread to stop when the service leaves the tree.
	void RunService::onAncestorChanged(const AncestorChanged&)
	{
		if (!getParent())
		{
			stopRequested = true;
			stateChangedCondition.notify_all();
		}
	}

	// Changes run state, allowing only valid transitions.
	__declspec(noinline) void RunService::setRunState(RunState next)
	{
		if (next == RS_RUNNING)
		{
			if (runState != RS_NORMAL && runState != RS_PAUSED)
				return;
		}
		else if (next == RS_PAUSED)
		{
			if (runState != RS_RUNNING)
				return;
		}
		else if (next == RS_NORMAL)
		{
			elapsedGameTime = 0.0;
		}
		RunState old = runState;
		if (old != next)
		{
			runState = next;
			Notifier<RunService, RunState>::raise(next);
			Notifier<RunService, RunTransition>::raise(RunTransition(old, next));
		}
	}

	// Marks all views as needing a redraw.
	void RunService::invalidateRunViews()
	{
		boost::mutex::scoped_lock guard(viewMutex);
		if (invalidRunViewCount != 0)
			return;
		invalidRunViewCount = views.size();
		if (invalidRunViewCount > 0)
		{
			for (std::map<IRunView*, bool>::iterator it = views.begin(); it != views.end(); ++it)
			{
				it->first->InvalidateRunView();
				it->second = false;
			}
			runViewsDoneCondition.notify_all();
		}
	}

	// Records that a view has redrawn and wakes the run thread when all have.
	void RunService::runViewValid(IRunView* view)
	{
		boost::mutex::scoped_lock guard(viewMutex);
		if (invalidRunViewCount == 0)
			return;
		std::map<IRunView*, bool>::iterator it = views.find(view);
		if (it != views.end())
		{
			if (!(*it).second)
			{
				--invalidRunViewCount;
				it->second = true;
			}
		}
		if (invalidRunViewCount == 0)
			runViewsDoneCondition.notify_all();
	}

	void RunService::addRunView(IRunView* view)
	{
		boost::mutex::scoped_lock guard(viewMutex);
		views[view] = true;
	}

	// Counts the view as done, then forgets it.
	void RunService::removeRunView(IRunView* view)
	{
		boost::mutex::scoped_lock guard(viewMutex);
		runViewValid(view);
		views.erase(view);
	}

	// Run thread loop: steps the data model, raises events and paces to the frame rate.
	void RunService::runProc(boost::shared_ptr<DataModel> dataModel)
	{
		double throttle = 0.0;
		double desiredTime = getRealTime();
		while (true)
		{
			if (throttleAt30Fps)
				desiredTime = std::max(desiredTime, getRealTime() - framePeriod) + framePeriod;
			else
				desiredTime = getRealTime();
			if (stopRequested)
				return;
			stepDataModel(dataModel);
			if (stopRequested)
				return;
			waitForRunViews();
			if (stopRequested)
				return;
			throttle = (desiredTime - getRealTime() + throttle) * 0.5;
			adjustThrottle(throttle);
			if (throttle > 0.0)
				sleepFor(throttle);
			if (stopRequested)
				return;
			stopwatch.tock();
			stopwatch.tick();
			uiTime = pendingUiTime;
			pendingUiTime = 0.0;
		}
	}

	// RunService::adjustThrottle (INFERRED name, no original symbol).
	void RunService::adjustThrottle(double throttle)
	{
		boost::mutex::scoped_lock lock(viewMutex);
		for (std::map<IRunView*, bool>::iterator it = views.begin(); it != views.end(); ++it)
			it->first->AdjustThrottle(throttle);
	}

	// Runs queued tasks and raises Heartbeat.
	void RunService::raiseHeartbeat(float step)
	{
		drainTasks();
		Notifier<RunService, Heartbeat>::raise(Heartbeat(gameTime(), step));
		event_Heartbeat.fire(this, step);
	}

	// Steps the data model under its lock and times the physics.
	void RunService::stepDataModel(boost::shared_ptr<DataModel> dataModel)
	{
		double start = getRealTime();
		DataModel::Lock lock(dataModel);
		dataModel->step(framePeriod);
		physicsTime = getRealTime() - start;
	}

	// Waits up to a second for all views to redraw.
	bool RunService::waitForRunViews()
	{
		double start = getRealTime();
		boost::xtime xt;
		boost::xtime_get(&xt, 1);
		xt.sec += 1;
		bool result = false;
		boost::mutex::scoped_lock lock(runMutex);
		if (invalidRunViewCount == 0 || runViewsDoneCondition.timed_wait(lock, xt))
			result = true;
		renderTime = getRealTime() - start;
		return result;
	}

	// Sleeps for the throttle time, or until the run state changes.
	void RunService::sleepFor(double throttle)
	{
		double zero = 0.0;
		const double& t = (zero > throttle) ? zero : throttle;
		throttle = t;
		boost::xtime xt;
		boost::xtime_get(&xt, 1);
		xt.nsec += (int)(throttle * 1000000000.0); // INFERRED: scale from the 00554e10 asm
		boost::mutex::scoped_lock lock(runMutex);
		stateChangedCondition.timed_wait(lock, xt);
	}

	double RunService::getPhysicsCpuPercent() const
	{
		return (1.0 / framePeriod) * physicsTime * 100.0;
	}

	double RunService::getRenderCpuPercent() const
	{
		return (1.0 / framePeriod) * renderTime * 100.0;
	}

	double RunService::getUiCpuPercent() const
	{
		return (1.0 / framePeriod) * uiTime * 100.0;
	}

	// Advances game time and raises Stepped.
	void RunService::raiseStepped(float step)
	{
		float time = static_cast<float>(elapsedGameTime += step);
		Notifier<RunService, Stepped>::raise(Stepped(time, step));
		event_Stepped.fire(this, time, step);
	}

	void RunService::requestStop()
	{
		stopRequested = true;
		stateChangedCondition.notify_all();
	}

	void RunService::stop()
	{
		if (runThread)
			runThread->join();
	}

	static Reflection::BoundFuncDesc<RunService, void(), 0> func_Run(
	    &RunService::run, "Run", Reflection::FunctionDescriptor::AnyCaller);
	static Reflection::BoundFuncDesc<RunService, void(), 0> func_Pause(
	    &RunService::pause, "Pause", Reflection::FunctionDescriptor::AnyCaller);
	static Reflection::BoundFuncDesc<RunService, void(), 0> func_Reset(
	    &RunService::reset, "Reset", Reflection::FunctionDescriptor::AnyCaller);
	// INFERRED: 0x7f2830 is the RunStateOwner.cpp initializer of the single exported RunService::event_Heartbeat
	// (object 00973b40, ctor 00556960,
	Reflection::SignalDesc<RunService, void(float)> RunService::event_Heartbeat("Heartbeat", "interval");
	Reflection::SignalDesc<RunService, void(float, float)> RunService::event_Stepped("Stepped", "time", "step");
}

// INFERRED: VS2008 rejects an explicit ctor instantiation (C2770); this unreferenced helper instantiates it implicitly.

void RBX::SpatialHash::doStats() const {}

namespace RBX
{
	// Asserts the object was removed from its bucket before destruction.
	IRenderable::~IRenderable()
	{
		RBXASSERT(index2d == -1);
		RBXASSERT(index3d == -1);
		RBXASSERT(bucket == NULL);
	}

	void IRenderable::shouldRenderSetDirty()
	{
		if (bucket)
			bucket->recomputeShouldRender(this);
	}

	IRenderableBucket::~IRenderableBucket()
	{
		RBXASSERT(renderable2ds.empty());
		RBXASSERT(renderable3ds.empty());
	}

	// Attaches the object to this bucket and files it in the draw lists.
	void IRenderableBucket::onAdded(IRenderable* iR)
	{
		RBXASSERT(iR->index2d == -1);
		RBXASSERT(iR->index3d == -1);
		RBXASSERT(iR->bucket == NULL);

		iR->bucket = this;
		recomputeShouldRender(iR);
	}

	// Removes the object from the draw lists and detaches it from the bucket.
	void IRenderableBucket::onRemoving(IRenderable* iR)
	{
		RBXASSERT(iR->bucket == this);

		if (iR->index2d >= 0)
			renderable2ds.fastRemove(iR);

		if (iR->index3d >= 0)
			renderable3ds.fastRemove(iR);

		iR->bucket = NULL;

		RBXASSERT(iR->index2d == -1);
		RBXASSERT(iR->index3d == -1);
	}

	// Adds or removes the object from the 2D and 3D lists to match what it wants drawn.
	void IRenderableBucket::recomputeShouldRender(IRenderable* iR)
	{
		RBXASSERT(iR->bucket == this);

		if (iR->shouldRender2d())
		{
			if (iR->index2d < 0)
				renderable2ds.fastAppend(iR);
		}
		else if (iR->index2d >= 0)
		{
			renderable2ds.fastRemove(iR);
		}

		if (iR->shouldRender3dAdorn())
		{
			if (iR->index3d < 0)
				renderable3ds.fastAppend(iR);
		}
		else if (iR->index3d >= 0)
		{
			renderable3ds.fastRemove(iR);
		}
	}

	void IRenderableBucket::render2dItems(Adorn* adorn)
	{
		for (int i = 0; i < renderable2ds.size(); ++i)
			renderable2ds[i]->render2d(adorn);
	}

	void IRenderableBucket::render3dAdornItems(Adorn* adorn)
	{
		for (int i = 0; i < renderable3ds.size(); ++i)
			renderable3ds[i]->render3dAdorn(adorn);
	}

	void StandardOut::print(MessageType type, const std::exception& exp)
	{
		print(type, exp.what());
	}

	// Runs a function and logs any standard exception, optionally rethrowing it.
	void StandardOut::print_exception(const boost::function0<void>& f, MessageType type, bool rethrow)
	{
		try
		{
			f();
		}
		catch (std::exception& ex)
		{
			singleton()->print(type, ex);

			if (rethrow)
				throw;
		}
	}

	boost::shared_ptr<StandardOut> StandardOut::singleton()
	{
		static boost::shared_ptr<StandardOut> standardOut(new StandardOut());
		return standardOut;
	}

	StandardOut::StandardOut() {}

	// Formats a message and writes it to the log at the matching severity.
	void StandardOut::print(MessageType type, const char* format, ...)
	{
		va_list argsList;
		va_start(argsList, format);
		std::string message = G3D::vformat(format, argsList);
		va_end(argsList);

		if (Log::current())
		{
			if (type == MESSAGE_ERROR)
				Log::current()->writeEntry(Log::Error, message.c_str());
			else if (type == MESSAGE_WARNING)
				Log::current()->writeEntry(Log::Warning, message.c_str());
			else if (type == MESSAGE_INFO)
				Log::current()->writeEntry(Log::Information, message.c_str());
		}

		if (Notifier<StandardOut, StandardOutMessage>::hasListeners())
		{
			boost::mutex::scoped_lock lock(sync);
			if (Notifier<StandardOut, StandardOutMessage>::hasListeners())
				Notifier<StandardOut, StandardOutMessage>::raise(StandardOutMessage(type, message.c_str()));
		}
	}

	void Debugable::dump(std::ostream& stream)
	{
		const std::type_info& type = typeid(*this);
		stream << type.name();
	}

	Debugable::AssertAction Debugable::assertAction = Debugable::IgnoreAssert; // 0094627c (.data, initial 1)
	bool Debugable::validatingDebug = false;                                   // 00974ac0 (.bss)
	Log::Severity Log::aggregateWorstSeverity = Log::Information; // INFERRED: address unknown, zero-initialised

	template<>
	std::string StringConverter<bool>::convertToString(const bool& value)
	{
		return value ? "true" : "false";
	}

	// Parses true or false in the common capitalisations.
	template<>
	bool StringConverter<bool>::convertToValue(const std::string& text, bool& value)
	{
		if (text == "true" || text == "True" || text == "TRUE")
		{
			value = true;
			return true;
		}
		if (text == "false" || text == "False" || text == "FALSE")
		{
			value = false;
			return true;
		}
		return false;
	}

	// Formats an int as text.
	template<>
	std::string StringConverter<int>::convertToString(const int& value)
	{
		char buffer[16];
		_snprintf(buffer, 16, "%d", value);
		return buffer;
	}

	// Formats an unsigned int as text.
	template<>
	std::string StringConverter<unsigned int>::convertToString(const unsigned int& value)
	{
		char buffer[16];
		_snprintf(buffer, 16, "%u", value);
		return buffer;
	}

	// Parses an unsigned int, returning false on bad input.
	template<>
	bool StringConverter<unsigned int>::convertToValue(const std::string& text, unsigned int& value)
	{
		unsigned length = text.size();
		if (length)
		{
			try
			{
				value = boost::lexical_cast<unsigned int>(text);
				return true;
			}
			catch (...)
			{
			}
		}
		return false;
	}

	// Formats a double, spelling out infinity and NaN.
	template<>
	std::string StringConverter<double>::convertToString(const double& value)
	{
		char buffer[64];
		if (value == std::numeric_limits<double>::infinity())
			return "INF";
		if (-std::numeric_limits<double>::infinity() == value)
			return "-INF";
		if (!(value < 0.0 || value >= 0.0))
			return "NAN";
		_snprintf(buffer, 64, "%.20g", value);
		return buffer;
	}

	VistaAPIs::~VistaAPIs()
	{
		if (gShell32DLLInst)
			FreeLibrary(gShell32DLLInst);
	}

	// Reports the process integrity level on Vista and later, or zero on older Windows.
	HRESULT VistaAPIs::GetIntegrity(PUCHAR pVal)
	{
		*pVal = 0;

		OSVERSIONINFOA osvi;
		ZeroMemory((char*)&osvi + sizeof(DWORD), sizeof(OSVERSIONINFOA) - sizeof(DWORD));
		osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOA);

		GetVersionExA(&osvi);

		if (osvi.dwMajorVersion < 6) // anything earlier than Windows Vista
			return S_OK;

		HANDLE hToken;
		HANDLE hProcess = GetCurrentProcess();
		if (!OpenProcessToken(hProcess, TOKEN_QUERY | TOKEN_QUERY_SOURCE, &hToken))
			return S_OK;

		DWORD dwLengthNeeded;
		if (!GetTokenInformation(hToken, TokenIntegrityLevel, NULL, 0L, &dwLengthNeeded))
		{
			if (GetLastError() == ERROR_INSUFFICIENT_BUFFER)
			{
				PTOKEN_MANDATORY_LABEL pTIL = (PTOKEN_MANDATORY_LABEL)LocalAlloc(LMEM_FIXED, dwLengthNeeded);

				if (pTIL)
				{
					if (GetTokenInformation(hToken, TokenIntegrityLevel, pTIL, dwLengthNeeded, &dwLengthNeeded))
					{
						DWORD dwIntegrityLevel = *GetSidSubAuthority(
						    pTIL->Label.Sid, (DWORD)(UCHAR)(*GetSidSubAuthorityCount(pTIL->Label.Sid) - 1));

						if (dwIntegrityLevel < SECURITY_MANDATORY_MEDIUM_RID)
							*pVal = 1;
						else if (dwIntegrityLevel < SECURITY_MANDATORY_HIGH_RID)
							*pVal = 2;
						else
							*pVal = 3;
					}

					LocalFree(pTIL);
				}
			}
		}

		CloseHandle(hToken);
		return S_OK;
	}

	// Loads SHGetKnownFolderPath from Shell32 if the system has it.
	VistaAPIs::VistaAPIs() : getKnownFolderPath(NULL)
	{
		gShell32DLLInst = LoadLibraryA("Shell32.dll");
		if (gShell32DLLInst)
			getKnownFolderPath = (GetKnownFolderPathPtr)GetProcAddress(gShell32DLLInst, "SHGetKnownFolderPath");
	}

	// Calls SHGetKnownFolderPath, or returns not implemented where it is missing.
	HRESULT VistaAPIs::SHGetKnownFolderPath(REFKNOWNFOLDERID folder, DWORD flags, HANDLE token, PWSTR* path)
	{
		if (getKnownFolderPath == NULL)
			return E_NOTIMPL;
		return getKnownFolderPath(folder, flags, token, path);
	}

	// Returns the cache folder, using the low-integrity internet cache when sandboxed.
	std::string FileSystem::getCacheDirectory(bool create)
	{
		VistaAPIs apis;
		UCHAR integrity;
		apis.GetIntegrity(&integrity);
		if (integrity == 1)
		{
			GUID internetCache;
			// FOLDERID_InternetCache. The closing brace is missing in the shipped string too.
			CLSIDFromString(L"{352481E8-33BE-4251-BA85-6007CAEDCF9D", &internetCache);
			PWSTR knownPath = NULL;
			if (apis.SHGetKnownFolderPath(internetCache, KF_FLAG_CREATE, NULL, &knownPath) != E_NOTIMPL)
			{
				ATL::CStringA path(knownPath);
				CoTaskMemFree(knownPath);
				path += "\\Roblox\\";
				if (create && !CreateDirectoryA(path, NULL) && GetLastError() != ERROR_ALREADY_EXISTS)
					return "";
				ATL::CPath cache(path);
				cache.AddBackslash();
				return (LPCSTR)cache;
			}
		}
		char path[MAX_PATH];
		HRESULT result = SHGetFolderPathAndSubDirA(NULL, CSIDL_COMMON_APPDATA | (create ? CSIDL_FLAG_CREATE : 0), NULL,
		    SHGFP_TYPE_CURRENT, "Roblox\\Cache", path);
		if (result == S_OK)
			return path;
		else
			return "";
	}

	// Returns a subfolder of the user's app data, choosing the location by integrity level.
	std::string FileSystem::getUserAppDataDirectory(bool create, const char* subDirectory)
	{
		VistaAPIs apis;
		UCHAR integrity;
		apis.GetIntegrity(&integrity);
		if (integrity > 0)
		{
			GUID folder;
			// FOLDERID_LocalAppDataLow when sandboxed, else FOLDERID_LocalAppData.
			if (integrity == 1)
				CLSIDFromString(L"{A520A1A4-1780-4FF6-BD18-167343C5AF16}", &folder);
			else
				CLSIDFromString(L"{F1B32785-6FBA-4FCF-9D55-7B8E7F157091}", &folder);
			PWSTR knownPath = NULL;
			if (apis.SHGetKnownFolderPath(folder, create ? KF_FLAG_CREATE : 0, NULL, &knownPath) != E_NOTIMPL)
			{
				ATL::CStringA path(knownPath);
				CoTaskMemFree(knownPath);
				path += "\\Roblox\\";
				if (create)
				{
					if (!CreateDirectoryA(path, NULL))
					{
						if (GetLastError() != ERROR_ALREADY_EXISTS)
							return "";
					}
				}
				if (subDirectory)
				{
					path += subDirectory;
					if (create)
					{
						if (!CreateDirectoryA(path, NULL))
						{
							if (GetLastError() != ERROR_ALREADY_EXISTS)
								return "";
						}
					}
				}
				ATL::CPath directory(path);
				directory.AddBackslash();
				return (LPCSTR)directory;
			}
		}
		int flags = create ? CSIDL_FLAG_CREATE : 0;
		std::string subPath("Roblox\\");
		if (subDirectory)
			subPath += subDirectory;
		ATL::CPath path;
		HRESULT result = SHGetFolderPathAndSubDirA(
		    NULL, CSIDL_APPDATA | flags, NULL, SHGFP_TYPE_CURRENT, subPath.c_str(), path.m_strPath.GetBuffer(MAX_PATH));
		if (result != S_OK)
			result = SHGetFolderPathAndSubDirA(NULL, CSIDL_COMMON_APPDATA | flags, NULL, SHGFP_TYPE_CURRENT,
			    subPath.c_str(), path.m_strPath.GetBuffer(MAX_PATH));
		if (result == S_OK)
		{
			path.m_strPath.ReleaseBuffer();
			path.AddBackslash();
			return (LPCSTR)path;
		}
		else
			return "";
	}
}

const RBX::Name* localScope = NULL;
LONG nextIndex = 0;
void initLocalScope();
boost::once_flag localScopeOnce = BOOST_ONCE_INIT;

namespace RBX
{
	// Creates a Windows GUID and converts it to a narrow string.
	void makeGuidString(std::string& result)
	{
		GUID guid;
		CoCreateGuid(&guid);
		wchar_t wide[64] = {0};
		StringFromGUID2(guid, wide, 64);
		char ansi[64];
		WideCharToMultiByte(CP_ACP, 0, wide, 64, ansi, 64, 0, 0);
		result = ansi;
	}

	// Makes an id of the form RBX followed by the GUID digits without braces or dashes.
	void Guid::generateGUID(std::string& result)
	{
		makeGuidString(result);
		result = "RBX" + result;
		result.erase(40, 1);
		result.erase(27, 1);
		result.erase(22, 1);
		result.erase(17, 1);
		result.erase(12, 1);
		result.erase(3, 1);
	}

	// Returns this process's id scope name, created once.
	const Name& Guid::getLocalScope()
	{
		boost::call_once(initLocalScope, localScopeOnce);
		return *localScope;
	}

	// Assigns the local scope and the next sequence number.
	Guid::Guid()
	{
		boost::call_once(initLocalScope, localScopeOnce);
		data.scope = localScope;
		data.index = InterlockedIncrement(&nextIndex);
	}

	// Orders two unordered pairs of ids, comparing one end of each and then the other.
	int Guid::compare(const Guid* a0, const Guid* a1, const Guid* b0, const Guid* b1)
	{
		int orderA = compare(a0, a1);
		int orderB = compare(b0, b1);
		const Guid* worseA = orderA == 1 ? a0 : a1;
		int order = compare(worseA, orderB == 1 ? b0 : b1);

		if (order != -1)
		{
			if (order != 0)
			{
				return order == 1;
			}

			const Guid* betterA = orderA == 1 ? a1 : a0;

			return compare(betterA, orderB == 1 ? b1 : b0);
		}

		return -1;
	}

	// Orders two ids by scope name, then by index.
	int Guid::compare(const Guid* a, const Guid* b)
	{
		const Name* scopeA = a ? a->data.scope : 0;
		const Name* scopeB = b ? b->data.scope : 0;
		int byScope = Name::compare(*scopeA, *scopeB);
		switch (byScope)
		{
		case -1:
			return -1;
		case 0: {
			int indexA = a ? a->data.index : 0;
			int indexB = b ? b->data.index : 0;
			if (indexA > indexB)
				return 1;
			return indexA < indexB ? -1 : 0;
		}
		default:
			return byScope == 1;
		}
	}

	std::string Guid::readableString(int scopeLength) const
	{
		return this->data.readableString(4);
	}

	// Formats the id as its index, prefixed with part of the scope name when a scope length is given.
	// INFERRED: the scope prefix is name.substr(min(3, size), min(scopeLength, 32)); buffer size from the frame (char
	// buf[64]).
	std::string Guid::Data::readableString(int scopeLength) const
	{
		char buf[64];
		if (scopeLength > 0)
		{
			std::string prefix = scope->name;
			prefix = prefix.substr((std::min<std::string::size_type>)(3, prefix.size()), (std::min)(scopeLength, 32));
			sprintf(buf, "%s_%d", prefix.c_str(), index);
		}
		else
			sprintf(buf, "%d", index);
		return buf;
	}
}

// Declares a freshly generated GUID as the local scope name.
void initLocalScope()
{
	std::string guid;
	RBX::Guid::generateGUID(guid);
	localScope = &RBX::Name::declare(guid.c_str(), -1);
}

namespace RBX
{
	void Guid::assign(Data value)
	{
		data = value;
	}

	// Sorts ids by scope string, then index.
	bool Guid::Data::operator<(const Data& other) const
	{
		const Name* o = other.scope;
		const Name* s = scope;
		switch (s == o ? 0 : s->toString().compare(o->toString()))
		{
		case -1:
			return true;
		case 0:
			return index < other.index;
		default:
			return false;
		}
	}

	InstanceHandle::InstanceHandle(Instance* target) : target(shared_from(target)) {}

	void InstanceHandle::linkTo(boost::shared_ptr<Instance> target)
	{
		this->target = target;
	}

	bool InstanceHandle::operatorLess(const InstanceHandle& other) const
	{
		return this->target < other.target;
	}

	bool InstanceHandle::empty() const
	{
		return !target;
	}
}

// The mutex guarding the name dictionary, made on first use.
boost::mutex& moo2()
{
	static boost::mutex m;
	return m;
}

// intentionally outside of the RBX namespace
boost::once_flag flag = BOOST_ONCE_INIT;

void initMoo()
{
	moo2();
}

static const RBX::Name* nullName;

static void initNullName()
{
	nullName = &RBX::Name::declare("", 0);
}

namespace RBX
{
	// seems to be inlined
	boost::mutex& Name::mutex()
	{
		boost::call_once(initMoo, flag);
		return moo2();
	}

	std::map<int, Name*>& Name::dictionary()
	{
		static std::map<int, Name*> d;
		return d;
	}

	std::map<std::string, Name*>& Name::
	    namMap() // owner 12-13 option A: header returns the base (?namMap@Name@RBX@@CAAAV?$map@...)
	{
		static NamMap n;
		return n;
	}

	// Returns the shared empty name, creating it once.
	const Name& Name::getNullName()
	{
		static boost::once_flag nullNameFlag = BOOST_ONCE_INIT;
		boost::call_once(initNullName, nullNameFlag);
		return *nullName;
	}

	// Returns the Name for a string, creating it and recording its dictionary index if needed.
	const Name& Name::declare(const char* sName, int dictionaryIndex)
	{
		if (!sName)
		{
			return getNullName();
		}

		boost::mutex::scoped_lock scoped_lock(mutex());

		NamMap::iterator iter = namMap().find(std::string(sName));
		if (iter != namMap().end())
		{
			if (dictionaryIndex != -1)
			{
				iter->second->dictionaryIndex = dictionaryIndex;
				dictionary()[dictionaryIndex] = iter->second;
			}
			return *iter->second;
		}
		else
		{
			Name* name = new Name(sName, dictionaryIndex);
			namMap()[sName] = name;
			dictionary()[dictionaryIndex] = name;
			return *name;
		}
	}

	// Returns the existing Name for a string, or the null name.
	const Name& Name::lookup(const std::string& sName)
	{
		;
		boost::mutex::scoped_lock scoped_lock(mutex());

		NamMap::iterator iter = namMap().find(sName);
		if (iter != namMap().end())
		{
			return *iter->second;
		}
		else
		{
			return getNullName();
		}
	}

	// Looks up a C string, mapping a null pointer to the null name.
	const Name& Name::lookup(const char* sName)
	{
		if (!sName)
		{
			return getNullName();
		}

		return lookup(std::string(sName));
	}

// Name::callDoDeclare<sX>() tail-jump thunks for names registered by their owner class; native util/Name.h.

	// Deletes every interned Name.
	Name::NamMap::~NamMap()
	{
		for (std::map<std::string, Name*>::iterator iter = this->begin(); iter != this->end(); iter++)
		{
			delete iter->second;
		}
	}
}

#define LODWORD(x) (*(DWORD*)(&x))

namespace RBX
{
	bool Math::isDenormal(float f)
	{
		return (LODWORD(f) & 0x7F800000) == 0 && (LODWORD(f) & 0x7FFFFF) != 0;
	}

	bool Math::isNanInfDenorm(float f)
	{
		return f == std::numeric_limits<float>::infinity() || f == -std::numeric_limits<float>::infinity() ||
		    f == std::numeric_limits<float>::quiet_NaN() || f == std::numeric_limits<float>::signaling_NaN();
	}

	bool Math::isNanInfDenormVector3(const G3D::Vector3& v)
	{
		return Math::isNanInfDenorm(v.x) || Math::isNanInfDenorm(v.y) || Math::isNanInfDenorm(v.z);
	}

	static bool isInvalid(float f)
	{
		return Math::isNanInfDenorm(f) || Math::isDenormal(f);
	}

	bool Math::isInvalidVector3(const G3D::Vector3& v)
	{
		return isInvalid(v.x) || isInvalid(v.y) || isInvalid(v.z);
	}

	// Zeroes any denormal components and reports whether it changed anything.
	bool Math::fixDenorm(G3D::Vector3& v)
	{
		bool fixed = false;

		float x = v.x;
		if (Math::isDenormal(x))
		{
			v.x = 0;
			fixed = true;
		}

		float y = v.y;
		if (Math::isDenormal(y))
		{
			v.y = 0;
			fixed = true;
		}

		float z = v.z;
		if (Math::isDenormal(z))
		{
			v.z = 0;
			fixed = true;
		}

		return fixed;
	}

	// True if the camera frame's rotation and position values are within sane limits.
	bool Math::legalCameraCoord(const G3D::CoordinateFrame& c)
	{
		int i = 0;
		const float* transMatArr = (const float*)c.translation;
		const float* rotMatArr = (const float*)c.rotation;
		for (; i < 3; i++, transMatArr++, rotMatArr += 4)
		{
			float rotValue = *rotMatArr;
			for (int j = 0; j < 3; j++)
			{
				if (!(rotValue > -1.2f && rotValue < 1.2f))
					return false;
			}
			float transValue = *transMatArr;
			if (!(transValue > -1000000.0f && transValue < 1000000.0f))
				return false;
		}
		return true;
	}

	const float& segSizeRadians()
	{
		static float ssr = Math::twoPi() / 256;
		return ssr;
	}

	float Math::rotationFromByte(unsigned char byteAngle)
	{
		float byteAngleFloat = byteAngle;
		return byteAngleFloat * segSizeRadians() - pi();
	}

	// Shifts an inertia tensor from the centre of mass to another point.
	G3D::Matrix3 Math::getIWorldAtPoint(
	    const G3D::Vector3& cofmPos, const G3D::Vector3& worldPos, const G3D::Matrix3& iWorldAtCofm, float mass)
	{
		G3D::Vector3 delta = worldPos - cofmPos;
		float deltaXSquared = delta.x * delta.x;
		float deltaYSquared = delta.y * delta.y;
		float deltaZSquared = delta.z * delta.z;
		float deltaYX = delta.y * delta.x;
		float deltaZX = delta.z * delta.x;
		float deltaZY = delta.z * delta.y;

		return iWorldAtCofm +
		    mass *
		    G3D::Matrix3(deltaZSquared + deltaYSquared, -deltaYX, -deltaZX, -deltaYX, deltaZSquared + deltaXSquared,
		        -deltaZY, -deltaZX, -deltaZY, deltaYSquared + deltaXSquared);
	}

	G3D::Matrix3 Math::momentToObjectSpace(const G3D::Matrix3& iWorld, const G3D::Matrix3& bodyRotation)
	{
		return bodyRotation.transpose() * iWorld * bodyRotation;
	}

	G3D::Matrix3 Math::momentToWorldSpace(const G3D::Matrix3& iBody, const G3D::Matrix3& bodyRotation)
	{
		return (bodyRotation * iBody) * bodyRotation.transpose();
	}

	G3D::Vector3 Math::toDiagonal(const G3D::Matrix3& m)
	{
		return G3D::Vector3(m[0][0], m[1][1], m[2][2]);
	}

	G3D::Matrix3 Math::fromDiagonal(const G3D::Vector3& v)
	{
		return G3D::Matrix3(v.x, 0, 0, 0, v.y, 0, 0, 0, v.z);
	}

	// True if every matrix entry is 0, 1 or -1.
	bool Math::isAxisAligned(const G3D::Matrix3& matrix)
	{
		for (int i = 0; i < 3; ++i)
		{
			for (int j = 0; j < 3; ++j)
			{
				float f = matrix[i][j];
				if (f != 0 && f != 1 && f != -1)
					return false;
			}
		}

		return true;
	}

	int Math::getOrientId(const G3D::Matrix3& matrix)
	{
		NormalId ColumnNormId = Vector3ToNormalId(matrix.getColumn(0));
		return Vector3ToNormalId(matrix.getColumn(1)) + 6 * ColumnNormId;
	}

	// Builds an axis-aligned rotation matrix from an orientation id.
	void Math::idToMatrix3(int orientId, G3D::Matrix3& matrix)
	{
		NormalId norm1 = intToNormalId(orientId / 6);
		NormalId norm2 = intToNormalId(orientId % 6);
		G3D::Vector3 norm1Vec3 = normalIdToVector3(norm1);
		G3D::Vector3 norm2Vec3 = normalIdToVector3(norm2);
		G3D::Vector3 cross = norm1Vec3.cross(norm2Vec3);
		matrix.setColumn(0, norm1Vec3);
		matrix.setColumn(1, norm2Vec3);
		matrix.setColumn(2, cross);
	}

	// Turns a frame slightly about its vertical axis.
	void Math::rotateAboutYLocal(G3D::CoordinateFrame& frame, float amount)
	{
		G3D::Vector3 look = frame.lookVector();
		G3D::Vector3 side(look.z, look.y, -look.x);
		frame.lookAt(frame.translation + (look + amount * side));
	}

	void Math::rotateAboutYGlobal(G3D::CoordinateFrame& frame, float radians)
	{
		G3D::Matrix3 rotation = G3D::Matrix3::fromAxisAngle(G3D::Vector3::unitY(), radians);
		frame.rotation = rotation * frame.rotation;
	}

	// Rotates a matrix about the Z axis.
	G3D::Matrix3 Math::rotateAboutZ(const G3D::Matrix3& matrix, float radians)
	{
		G3D::Matrix3 m(G3D::Matrix3::identity());
		float sinR = sin(radians);
		float cosR = cos(radians);

		m.setColumn(0, G3D::Vector3(cosR, sinR, 0));
		m.setColumn(1, G3D::Vector3(-sinR, cosR, 0));

		return matrix * m;
	}

	// Snaps a rotation matrix to the closest set of world axes.
	G3D::Matrix3 Math::snapToAxes(const G3D::Matrix3& align)
	{
		G3D::Matrix3 dots;
		float best = 0.0f;
		int bestRow = -1;
		int bestColumn = -1;

		for (int i = 0; i < 3; i++)
		{
			G3D::Vector3 column = align.getColumn(i);
			for (int j = 0; j < 3; j++)
			{
				float product = G3D::Matrix3::identity().getColumn(j).dot(column);
				dots[i][j] = product;
				if (fabs(product) > fabs(best))
				{
					bestRow = i;
					bestColumn = j;
					best = product;
				}
			}
		}

		G3D::Vector3 bestAxis = G3D::Matrix3::identity().getColumn(bestColumn);
		if (best < 0.0f)
		{
			bestAxis *= -1.0f;
		}

		int secondRow = -1;
		int secondColumn = -1;
		float secondBest = 0.0f;

		for (int i = 0; i < 3; i++)
		{
			if (i != bestRow)
			{
				for (int j = 0; j < 3; j++)
				{
					if (j != bestColumn)
					{
						if (fabs(dots[i][j]) > fabs(secondBest))
						{
							secondBest = dots[i][j];
							secondRow = i;
							secondColumn = j;
						}
					}
				}
			}
		}

		G3D::Vector3 secondAxis = G3D::Matrix3::identity().getColumn(secondColumn);
		if (secondBest < 0.0f)
		{
			secondAxis *= -1.0f;
		}

		int thirdRow = 3 - secondRow - bestRow;
		int thirdColumn = 3 - secondColumn - bestColumn;
		G3D::Vector3 thirdAxis = G3D::Matrix3::identity().getColumn(thirdColumn);
		if (dots[thirdRow][thirdColumn] < 0.0f)
		{
			thirdAxis *= -1.0f;
		}

		G3D::Matrix3 result;
		result.setColumn(bestRow, bestAxis);
		result.setColumn(secondRow, secondAxis);
		result.setColumn(thirdRow, thirdAxis);
		return result;
	}

	G3D::Vector3 Math::iRoundVector3(const G3D::Vector3& point)
	{
		return G3D::Vector3(Math::iRound(point.x), Math::iRound(point.y), Math::iRound(point.z));
	}

	// Returns the angle of a 2D vector from the X axis, from 0 to two pi.
	float Math::angleToE0(const G3D::Vector2& v)
	{
		G3D::Vector2 copy(v);
		copy.unitize();

		float f = acos(copy.x);
		if (copy.y < 0)
			return 2 * pi() - f; // 0x40c90fdb at 0083db44 (2 * pi()), not twoPi() 0x40c90fda
		return f;
	}

	// Returns the angle between two unit vectors, clamped against rounding.
	float Math::angle(const G3D::Vector3& v0, const G3D::Vector3& v1)
	{
		float f = v0.dot(v1);
		if (f >= 1)
			return 0;
		if (f <= -1)
			return pi();
		return acos(f);
	}

	// Returns the elevation of a unit vector, clamped to straight up and down.
	// INFERRED: name of 005de190, chosen from the util/Math.h member whose body fits.
	float Math::elevationAngle(const G3D::Vector3& v)
	{
		if (v.y >= 1)
			return piHalf();
		if (v.y <= -1)
			return -piHalf();
		return asin(v.y);
	}

	// Compares two vectors component by component within a tolerance.
	bool Math::fuzzyEq(const G3D::Vector3& v0, const G3D::Vector3& v1, float epsilon)
	{
		for (int i = 0; i < 3; i++)
		{
			if (!Math::fuzzyEq(v0[i], v1[i], epsilon))
				return false;
		}

		return true;
	}

	// Compares two matrices entry by entry within a tolerance.
	bool Math::fuzzyEq(const G3D::Matrix3& m0, const G3D::Matrix3& m1, float epsilon)
	{
		for (int i = 0; i < 3; i++)
		{
			for (int j = 0; j < 3; j++)
			{
				if (!Math::fuzzyEq(m0[i][j], m1[i][j], epsilon))
					return false;
			}
		}

		return true;
	}

	// Compares two coordinate frames with separate position and rotation tolerances.
	bool Math::fuzzyEq(const G3D::CoordinateFrame& c0, const G3D::CoordinateFrame& c1, float epsT, float epsR)
	{
		bool tRes = Math::fuzzyEq(c0.translation, c1.translation, epsT);
		if (!tRes)
			return false;

		bool rRes = Math::fuzzyEq(c0.rotation, c1.rotation, epsR);
		return rRes ? true : false;
	}

	// Compares two floats with a tolerance relative to their size.
	bool Math::fuzzyEq(float f0, float f1, float epsilon) // inlined into 005de1d0 / 005de230
	{
		float num1 = fabs(f0) + 1;
		float num2 = fabs(f0 - f1);

		return (f0 == f1 || num2 <= num1 * epsilon);
	}

	// Returns the axis permutation and signs of one rotation that best match a target rotation.
	G3D::Matrix3 Math::alignAxesClosest(const G3D::Matrix3& align, const G3D::Matrix3& target)
	{
		float dots[3][3];
		int maxI = -1, maxJ = -1;
		float maxDot = 0.0f;

		for (int i = 0; i < 3; i++)
		{
			G3D::Vector3 aAxis = align.getColumn(i);
			for (int j = 0; j < 3; j++)
			{
				G3D::Vector3 tAxis = target.getColumn(j);
				float atDot = aAxis.dot(tAxis);
				dots[i][j] = atDot;

				if (fabs(atDot) > fabs(maxDot))
				{
					maxI = i;
					maxJ = j;
					maxDot = atDot;
				}
			}
		}

		float mult = (maxDot >= 0.0f) ? 1.0f : -1.0f;
		G3D::Vector3 bestV = align.getColumn(maxI) * mult;

		float maxDot1 = 0.0f;
		int maxI1 = -1, maxJ1 = -1;

		for (int i = 0; i < 3; i++)
		{
			if (i != maxI)
				for (int j = 0; j < 3; j++)
				{
					if (j != maxJ && fabs(dots[i][j]) > fabs(maxDot1))
					{
						maxDot1 = dots[i][j];
						maxI1 = i;
						maxJ1 = j;
					}
				}
		}

		float mult1 = (maxDot1 >= 0.0f) ? 1.0f : -1.0f;
		G3D::Vector3 secondV = align.getColumn(maxI1) * mult1;

		int maxI2 = (3 - maxI1) - maxI;
		int maxJ2 = (3 - maxJ1) - maxJ;

		float maxDot2 = dots[maxI2][maxJ2];
		float mult2 = (maxDot2 >= 0.0f) ? 1.0f : -1.0f;

		G3D::Vector3 thirdV = align.getColumn(maxI2) * mult2;

		G3D::Matrix3 result;
		result.setColumn(maxJ, bestV);
		result.setColumn(maxJ1, secondV);
		result.setColumn(maxJ2, thirdV);

		return result;
	}

	// Returns which face of an object points closest to a world direction.
	NormalId Math::getClosestObjectNormalId(const G3D::Vector3& worldV, const G3D::Matrix3& objectR)
	{
		G3D::Vector3 worldObjMul = worldV * objectR;
		float absX = fabs(worldObjMul.x);
		float absY = fabs(worldObjMul.y);
		float absZ = fabs(worldObjMul.z);
		if (absX > absY)
		{
			if (absX > absZ)
			{
				return worldObjMul.x > 0 ? NORM_X : NORM_X_NEG;
			}
			else
			{
				return worldObjMul.z > 0 ? NORM_Z : NORM_Z_NEG;
			}
		}
		else if (absY > absZ)
		{
			return worldObjMul.y > 0 ? NORM_Y : NORM_Y_NEG;
		}
		return worldObjMul.z > 0 ? NORM_Z : NORM_Z_NEG;
	}

	G3D::Vector3 Math::vector3Abs(const G3D::Vector3& v)
	{
		return G3D::Vector3(fabs(v.x), fabs(v.y), fabs(v.z));
	}

	float Math::getHeading(const G3D::Vector3& look)
	{
		return atan2(-look.x, -look.z);
	}

	// Returns the pitch angle of a look vector, clamped at straight up and down.
	float Math::getElevation(const G3D::Vector3& look)
	{
		if (look.y >= 1.0f)
			return (float)G3D_HALF_PI;
		if (look.y <= -1.0f)
			return (float)-G3D_HALF_PI;
		return asin(look.y);
	}

	// INFERRED: inlined below without the range checks of getElevation.
	static inline float elevationOf(const G3D::Vector3& look)
	{
		return asin(look.y);
	}

	// Extracts heading and elevation angles from a frame's look vector.
	void Math::getHeadingElevation(const G3D::CoordinateFrame& c, float& heading, float& elevation)
	{
		G3D::Vector3 lookVector = c.getLookVector();

		heading = Math::getHeading(lookVector);
		elevation = elevationOf(lookVector);
	}

	// Aims a frame using heading and elevation angles.
	void Math::setHeadingElevation(G3D::CoordinateFrame& c, float heading, float elevation)
	{
		float Y = sin(elevation);
		float horizontal = sqrtf(1 - Y * Y);
		float X = -(sin(heading) * horizontal);
		float Z = -(horizontal * cos(heading));
		c.lookAt(c.translation + G3D::Vector3(X, Y, Z).direction());
	}

	// Rotates a matrix about Y by a number of quarter turns.
	void Math::rotateMatrixAboutY90(G3D::Matrix3& matrix, int times)
	{
		static G3D::Matrix3 y90(0, 0, 1, 0, 1, 0, -1, 0, 0);

		for (int i = 0; i < times; ++i)
		{
			matrix = y90 * matrix;
		}
	}

	const G3D::Matrix3& Math::matrixRotateY()
	{
		static G3D::Matrix3 rotateY(0, 0, 1, 0, 1, 0, -1, 0, 0);
		return rotateY;
	}

	const G3D::Matrix3& Math::matrixTiltZ()
	{
		static G3D::Matrix3 tiltZ(0, 1, 0, -1, 0, 0, 0, 0, 1);
		return tiltZ;
	}

	const G3D::Matrix3& Math::matrixTiltNegativeZ()
	{
		static G3D::Matrix3 tiltNegativeZ(0, -1, 0, 1, 0, 0, 0, 0, 1);
		return tiltNegativeZ;
	}

	// Quadrants 0 and 2 build the X tilts, 1 and 3 copy the Z tilts, the default is identity.
	const G3D::Matrix3 Math::matrixTiltQuadrant(int quadrant)
	{
		switch (quadrant)
		{
			case 0:
				return G3D::Matrix3(1, 0, 0, 0, 0, -1, 0, 1, 0);
			case 1:
				return matrixTiltZ();
			case 2:
				return G3D::Matrix3(1, 0, 0, 0, 0, 1, 0, -1, 0);
			case 3:
				return matrixTiltNegativeZ();
			default:
				return G3D::Matrix3::identity();
		}
	}

	int Math::toYAxisQuadrant(const G3D::CoordinateFrame& c)
	{
		float heading = getHeading(c.lookVector());
		return (int)floor((heading + 2 * Math::pi() + Math::pi() / 4) * 4 / G3D::twoPi()) % 4;
	}

	// Returns the focus frame levelled so it keeps only its heading.
	G3D::CoordinateFrame Math::getFocusSpace(const G3D::CoordinateFrame& focus)
	{
		G3D::Vector3 look = focus.lookVector();
		float heading = Math::getHeading(look);

		G3D::CoordinateFrame cf(focus);
		Math::setHeadingElevation(cf, heading, 0);
		return cf;
	}

	// Quantises an angle in radians to a single byte.
	G3D::uint8 rotationToByteBase(float angle)
	{
		RBXASSERT(angle <= Math::pi());
		RBXASSERT(angle >= -Math::pi());

		float result = (angle + Math::pi()) / segSizeRadians();
		int resInt = G3D::iRound(result);

		RBXASSERT(resInt >= -1);
		RBXASSERT(resInt <= 256);

		resInt = std::max(0, resInt);
		resInt = std::min(255, resInt);

		G3D::uint8 byte = (G3D::uint8)resInt;

		RBXASSERT(byte <= 255);

		return byte;
	}

	G3D::uint8 Math::rotationToByte(float angle)
	{
		return rotationToByteBase(Math::radWrap(angle));
	}

	G3D::Vector3 Math::toGrid(const G3D::Vector3& v, const G3D::Vector3& grid)
	{
		G3D::Vector3 units = v / grid;
		return grid * Math::iRoundVector3(units);
	}

	G3D::Vector3 Math::toGrid(const G3D::Vector3& v, float grid)
	{
		return Math::toGrid(v, G3D::Vector3(grid, grid, grid));
	}

	G3D::CoordinateFrame Math::snapToGrid(const G3D::CoordinateFrame& snap, float grid)
	{
		return G3D::CoordinateFrame(Math::snapToAxes(snap.rotation), Math::toGrid(snap.translation, grid));
	}

	G3D::CoordinateFrame Math::snapToGrid(const G3D::CoordinateFrame& snap, const G3D::Vector3& grid)
	{
		return G3D::CoordinateFrame(Math::snapToAxes(snap.rotation), Math::toGrid(snap.translation, grid));
	}

	// True if each axis of one matrix lines up with some axis of the other within a tolerance.
	bool Math::fuzzyAxisAligned(const G3D::Matrix3& m0, const G3D::Matrix3& m1, float radTolerance)
	{
		G3D::Vector3 vectors[3] = {G3D::Vector3(), G3D::Vector3(), G3D::Vector3()};

		for (int i = 0; i < 3; i++)
		{
			vectors[i] = m1.getColumn(i);
		}

		for (int i = 0; i < 3; i++)
		{
			G3D::Vector3 m0Column = m0.getColumn(i);
			G3D::Vector3* vector = vectors;
			int count = 0;
			while (count < 3)
			{
				G3D::Vector3 cross = m0Column.cross(*vector);
				if (sqrtf(cross.z * cross.z + cross.y * cross.y + cross.x * cross.x) < radTolerance)
					break;
				count++;
				vector++;
				if (count >= 3)
					return false;
			}
		}
		return true;
	}

	bool Math::isOrthonormal(const G3D::Matrix3& m)
	{
		return m.isOrthonormal();
	}

	// Re-orthonormalises a matrix only if it has drifted, returning whether it did.
	bool Math::orthonormalizeIfNecessary(G3D::Matrix3& m)
	{
		if (!Math::isOrthonormal(m))
		{
			m.orthonormalize();
			return true;
		}

		return false;
	}

	// Returns the vector's components sorted in ascending order.
	G3D::Vector3 Math::sortVector3(const G3D::Vector3& v)
	{
		G3D::Vector3 result = v;

		if (result.z < result.y)
		{
			std::swap(result.z, result.y);
		}

		if (result.y < result.x)
		{
			std::swap(result.y, result.x);
		}

		if (result.z < result.y)
		{
			std::swap(result.z, result.y);
		}

		return result;
	}

	float Math::maxAxisLength(const G3D::Vector3& v)
	{
		G3D::Vector3 vAbs = Math::vector3Abs(v);
		return std::max(vAbs.x, std::max(vAbs.y, vAbs.z));
	}

	// Intersects a ray with a plane, returning false and infinity when it misses.
	bool Math::intersectRayPlane(const G3D::Ray& ray, const G3D::Plane& plane, G3D::Vector3& hit)
	{
		float dotProd = ray.direction.dot(plane.normal());
		if (plane.halfSpaceContains(ray.origin))
		{
			if (!(dotProd < 0.0f))
			{
				hit = G3D::Vector3::inf();
				return false;
			}
		}
		else if (!(dotProd > 0.0f))
		{
			hit = G3D::Vector3::inf();
			return false;
		}
		G3D::Line myLine = G3D::Line::fromPointAndDirection(ray.origin, ray.direction);
		hit = myLine.intersection(plane);
		return true;
	}

	// Returns the point on one ray closest to another ray.
	G3D::Vector3 Math::closestPointOnRay(const G3D::Ray& pointOnRay, const G3D::Ray& otherRay)
	{
		G3D::Vector3 pa = pointOnRay.origin;
		G3D::Vector3 pPlane = otherRay.origin;
		G3D::Vector3 ua = pointOnRay.direction;
		G3D::Vector3 ub = otherRay.direction;
		G3D::Vector3 p = pPlane - pa;
		float uaub = ua.dot(ub);
		float q1 = ua.dot(p);
		float q2 = -ub.dot(p);
		float d = 1 - uaub * uaub;
		if (d > 1e-5)
		{
			float alpha = (q1 + uaub * q2) / d;
			return pa + alpha * ua;
		}
		return pa;
	}

	// Returns the fixed rotation matrix for a face id.
	const G3D::Matrix3& Math::getAxisRotationMatrix(int face)
	{
		static G3D::Matrix3 y = G3D::Matrix3::fromEulerAnglesXYZ(0, 0, G3D::halfPi());
		static G3D::Matrix3 z = G3D::Matrix3::fromEulerAnglesXYZ(0, G3D::halfPi(), 0);
		static G3D::Matrix3 y_neg = G3D::Matrix3(y);
		static G3D::Matrix3 z_neg = G3D::Matrix3(z);

		switch (face)
		{
			case NORM_X:
				return G3D::Matrix3::identity();
			case NORM_Y:
				return y;
			case NORM_Z:
				return z;
			case NORM_Y_NEG:
				return y_neg;
			case NORM_Z_NEG:
				return z_neg;
			default:
				return G3D::Matrix3::identity();
		}
	}

	float Math::radWrap(float rad)
	{
		if (rad >= -pi() && rad < pi())
			return rad;

		float rot = 1 / twoPi();
		float f = floor((rad + pi()) * rot);
		return rad - Math::iRound(f) * twoPi();
	}

	// Returns the launch angle needed to hit a target at a distance and height, or 45 degrees.
	float __cdecl ballisticAngle(float speed, float distance, float height, float gravity)
	{
		double g = fabs(gravity);
		double disc = speed * speed * speed * speed - (distance * distance * g + 2.0 * (speed * speed) * height) * g;
		if (disc <= 0.0)
			return (float)(G3D_PI / 4);
		double root = sqrt(disc);
		double speedSquared = speed * speed;
		double upper = atan((root + speedSquared) / (distance * g));
		speed = (float)upper;
		double lower = atan((speedSquared - root) / (g * distance));
		gravity = (float)lower;
		const float* result = lower < upper ? &gravity : &speed;
		return *result;
	}

	// Copies all four quaternion components.
	Quaternion& Quaternion::operator=(const Quaternion& other)
	{
		w = other.w;
		x = other.x;
		y = other.y;
		z = other.z;
		return *this;
	}

	// Builds a quaternion from a rotation matrix.
	Quaternion::Quaternion(const G3D::Matrix3& rot)
	{
		float fTrace = rot[0][0] + rot[1][1] + rot[2][2];
		float fRoot;

		if (fTrace > 0.0f)
		{
			fRoot = sqrt(fTrace + 1);
			w = 0.5f * fRoot;
			fRoot = 0.5f / fRoot;
			x = (rot[2][1] - rot[1][2]) * fRoot;
			y = (rot[0][2] - rot[2][0]) * fRoot;
			z = (rot[1][0] - rot[0][1]) * fRoot;
		}
		else
		{
			if (rot[0][0] > rot[1][1] && rot[0][0] > rot[2][2])
			{
				fRoot = -sqrt(1.0f + rot[0][0] - rot[1][1] - rot[2][2]);
				x = 0.5f * fRoot;
				fRoot = 0.5f / fRoot;
				y = (rot[1][0] + rot[0][1]) * fRoot;
				z = (rot[2][0] + rot[0][2]) * fRoot;
				w = (rot[2][1] - rot[1][2]) * fRoot;
			}
			else
			{
				if (rot[1][1] > rot[2][2])
				{
					fRoot = -sqrt(1.0f + rot[1][1] - rot[0][0] - rot[2][2]);
					y = 0.5f * fRoot;
					fRoot = 0.5f / fRoot;
					x = (rot[1][0] + rot[0][1]) * fRoot;
					z = (rot[2][1] + rot[1][2]) * fRoot;
					w = (rot[0][2] - rot[2][0]) * fRoot;
				}
				else
				{
					fRoot = -sqrt(1.0f + rot[2][2] - rot[0][0] - rot[1][1]);
					z = 0.5f * fRoot;
					fRoot = 0.5f / fRoot;
					x = (rot[2][0] + rot[0][2]) * fRoot;
					y = (rot[2][1] + rot[1][2]) * fRoot;
					w = (rot[1][0] - rot[0][1]) * fRoot;
				}
			}
		}
	}

	// Writes the quaternion as a rotation matrix.
	void Quaternion::toRotationMatrix(G3D::Matrix3& rot) const
	{
		float fTx = 2.0f * x;
		float fTy = 2.0f * y;
		float fTz = 2.0f * z;
		float fTxx = fTx * x;
		float fTxy = fTy * x;
		float fTxz = fTz * x;
		float fTwx = fTx * w;
		float fTwy = fTy * w;
		float fTwz = fTz * w;
		float fTyy = fTy * y;
		float fTyz = fTz * y;
		float fTzz = fTz * z;

		rot[0][0] = 1.0 - (fTyy + fTzz);
		rot[0][1] = fTxy - fTwz;
		rot[0][2] = fTxz + fTwy;
		rot[1][0] = fTxy + fTwz;
		rot[1][1] = 1.0 - (fTxx + fTzz);
		rot[1][2] = fTyz - fTwx;
		rot[2][0] = fTxz - fTwy;
		rot[2][1] = fTyz + fTwx;
		rot[2][2] = 1.0 - (fTxx + fTyy);
	}

	// Returns the largest of |x|, |y|, |z|, |w|.
	float Quaternion::maxComponent() const
	{
		return std::max(std::max(fabs(x), fabs(y)), std::max(fabs(z), fabs(w)));
	}
}

namespace RBX
{
	bool WordList::ContainsProfanity(std::string word)
	{
		boost::algorithm::to_lower(word);
		return blacklist.find(word) != blacklist.end();
	}

	WordList::~WordList() {}

	WordList::WordList()
	{
		std::string fileName = LDraw2Lua::resolveMapPath("Fonts\\diogenes.fnt");
		std::ifstream file(fileName.c_str());
		std::string line;

		while (std::getline(file, line, '\n'))
		{
			boost::algorithm::to_lower(line);
			boost::algorithm::trim(line);
			blacklist.insert(line);
		}

		file.close();
	}

	ProfanityFilter::ProfanityFilter() {}

	ProfanityFilter::~ProfanityFilter() {}

	bool ProfanityFilter::ContainsProfanity(std::string text)
	{
		boost::algorithm::to_lower(text);

		std::vector<std::string> words;
		boost::algorithm::split(words, text, boost::algorithm::is_any_of(" !.?,:;><[]{}|\\/@#$%^&*()_-+=\""));

		for (unsigned int i = 0; i < words.size(); i++)
		{
			if (wordList.ContainsProfanity(words[i]))
				return true;
		}

		return false;
	}
}
