// SleepStage.cpp
// Physics stage that decides which assemblies sleep or wake and which contacts are stepped.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define RBX_PROFILING_MARK_NOINLINE
#include "v8world/SleepStage.h"
#include "v8world/SimJobStage.h"
#include "v8kernel/Body.h"
#include "v8world/Joint.h"
#include "v8world/Primitive.h"
#include "util/Profiling.h"
#include "v8world/World.h"

namespace RBX
{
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
}

#include "v8world/SpatialHash.h"
#include "v8world/Contact.h"
#include "v8world/ContactManager.h"
#include <G3D/AABox.h>
#include <G3D/CollisionDetection.h>

namespace RBX
{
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
