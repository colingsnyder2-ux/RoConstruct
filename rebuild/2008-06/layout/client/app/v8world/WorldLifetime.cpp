// native-flags: /I{headers}/variants/kernel-stages /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/engine-world
#undef _RELEASEASSERT
#include "v8world/World.h"
#include "v8world/JointStage.h"
#include "v8world/CleanStage2008.h"
#include "v8world/Contact.h"
#include "util/Debug.h"
#include "v8world/ContactManager.h"
#include "v8world/SpatialHash.h"
#include "v8world/IWorldStage.h"
#include "v8world/Assembly.h"
// (CollisionStage.h omitted: donor header needs COLLISION_STAGE, which the 2008 kernel-stages enum lacks)
#include "v8world/SleepStage.h"
#include "v8world/ClumpStage.h"
#include "v8world/SimJobStage.h"
#include "v8world/JointBuilder.h"

namespace RBX {
World::World() : 
		throttlePercentage(100.0f),
        contactManager(new ContactManager(this)),
		jointStage(new CleanStage(NULL, this)), // 005ea920: first 2008 stage is a CleanStage 0064a310 (new 0x10); it news the JointStage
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
            // INFERRED/PARKED: the donor also hooks the collision (absent in 2008), sleep and kernel profilers under "World Step" here;
            // the exe does it through the 2008 stage/kernel layouts (Kernel2008.h profilingKernel +0x20), which this unit's headers
            // cannot name yet (kernel-stages and the donor stage headers conflict). Profiling-only; dropped so World() does not
            // dereference the donor Kernel layout.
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
