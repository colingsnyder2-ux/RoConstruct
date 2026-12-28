// SleepStage.cpp
// Physics stage that decides which assemblies sleep or wake and which contacts are stepped.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define RBX_PROFILING_MARK_NOINLINE
#include "v8world/SleepStage2008.h"
#include "v8world/SimJobStage2008.h"
#include "v8kernel/Body2008.h"
#include "v8world/Joints2008.h"
#include "v8world/Primitive2008.h"
#include "util/Profiling.h"
#include "v8world/World2008.h"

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

				bool canCollide = !p0->getDragging() && !p0->getFlag0xab() && !p1->getDragging() && !p1->getFlag0xab();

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
