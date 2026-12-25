// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS
#define RBX_PROFILING_MARK_NOINLINE
#undef _RELEASEASSERT
#include "v8world/World.h"
#include "v8world/ContactManager.h"
#include "v8world/CleanStage2008.h"
#include "v8world/SpatialHash2008.h"
#include "v8world/SimJobStage2008.h"
#include "v8world/SleepStage.h"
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
