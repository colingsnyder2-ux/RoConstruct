// =============================================================================
// world__WorldLifetime.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/world__WorldLifetime.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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
#include "v8world/SleepStage.h"
#include "v8world/ClumpStage.h"
#include "v8world/SimJobStage.h"
#include "v8world/JointBuilder.h"

namespace RBX
{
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
