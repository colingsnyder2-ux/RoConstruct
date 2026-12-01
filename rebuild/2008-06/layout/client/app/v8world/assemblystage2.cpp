// =============================================================================
// assemblystage2__AppUnit66CAssemblyStage.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/assemblystage2__AppUnit66CAssemblyStage.cpp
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
#include "AppUnit66C/AssemblyStage.h"
#include "v8world/Joints2008.h"
#include "v8world/SleepStage2008.h"
#include "v8world/SimJobStage2008.h"
#include "util/Profiling.h"

namespace RBX
{
	IStage::StageType AssemblyStage::getStageType()
	{
		return ASSEMBLY_STAGE;
	}

	SleepStage::SleepStage(IStage* upstream, World* world)
		: IWorldStage(upstream, new SimJobStage(this, world), world),
		  numContactsInStage(0),
		  numContactsInKernel(0),
		  throttling(false),
		  uiStepId(-1),
		  field1d8(0),
		  externalBodyForceAdded(false),
		  profilingCollision(new Profiling::CodeProfiler("Collision")),
		  profilingWake(new Profiling::CodeProfiler("Wake")),
		  profilingSleep(new Profiling::CodeProfiler("Sleep"))
	{
	}

	AssemblyStage::AssemblyStage(IStage* upstream, World* world)
		: IWorldStage(upstream, new SleepStage(this, world), world)
	{
	}

	AssemblyStage::~AssemblyStage()
	{
	}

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
}
