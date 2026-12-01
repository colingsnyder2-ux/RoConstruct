// =============================================================================
// DataModelEvaluate.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/DataModelEvaluate.cpp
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

#ifdef NATIVE_DATAMODEL_EVALUATE_DECLARATIONS
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "util/RunStateOwner.h"
#include "util/IMetric.h"
#include "util/Log.h"
#include "util/Utilities.h"
#include "v8world/World.h"
#include "v8kernel/Kernel.h"
#include "v8world/Contact.h"
#include "v8kernel/Connector.h"
#include <G3D/format.h>
#include <stdio.h>

namespace RBX
{
	static std::string report(double time)
	{
		if (time > 0.0)
		{
			std::string t = Log::formatTime(time);
			int percent = (int)(time * 3000.0);
			char buffer[256];
			sprintf(buffer, "%i %%  %s (%.3gfps)", percent, t.c_str(), 1.0 / time);
			return std::string(buffer);
		}
		else
		{
			return Log::formatTime(time);
		}
	}

	std::string DataModel::evaluate(const std::string& valueName) const
	{
		World* world = workspace->getWorld();

		if (valueName == "SimCpu")
			return report(runService->unknown0x1c8);
		if (valueName == "GfxCpu")
			return report(runService->unknown0x1d0);
		if (valueName == "UiCpu")
			return report(runService->unknown0x1d8);
		if (valueName == "IdleCpu")
			return G3D::format("%.2g %%", runService->getIdleCpuPercent());
		if (valueName == "FPS")
			return G3D::format("%.3g", runService->frameRate());
		if (valueName == "drawId")
			return StringConverter<int>::convertToString(drawId);
		if (valueName == "graphicsMode")
			return tempMetric->getMetric(valueName);
		if (valueName == "FRM")
			return tempMetric->getMetric(valueName);
		if (valueName == "Particles")
			return tempMetric->getMetric(valueName);
		if (valueName == "Shadows")
			return tempMetric->getMetric(valueName);
		if (valueName == "antiAliasing")
			return tempMetric->getMetric(valueName);
		if (valueName == "bevels")
			return tempMetric->getMetric(valueName);
		if (valueName == "videoMemory")
			return tempMetric->getMetric(valueName);
		if (valueName == "GfxTime")
			return tempMetric->getMetric(valueName);
		if (valueName == "numPrimitives")
			return StringConverter<int>::convertToString(world->getNumPrimitives());
		if (valueName == "numJoints")
			return StringConverter<int>::convertToString(world->getNumJoints());
		if (valueName == "numContacts")
			return StringConverter<int>::convertToString(world->getNumContacts());
		if (valueName == "numContactsInCollisionStage")
			return StringConverter<int>::convertToString(world->getMetric(IWorldStage::NUM_CONTACTSTAGE_CONTACTS));
		if (valueName == "numSteppingContacts")
			return StringConverter<int>::convertToString(world->getMetric(IWorldStage::NUM_STEPPING_CONTACTS));
		if (valueName == "numTouchingContacts")
			return StringConverter<int>::convertToString(world->getMetric(IWorldStage::NUM_TOUCHING_CONTACTS));
		if (valueName == "maxTreeDepth")
			return StringConverter<int>::convertToString(world->getMetric(IWorldStage::MAX_TREE_DEPTH));
		if (valueName == "contactPairHitRatio")
			return StringConverter<float>::convertToString(BlockBlockContact::contactPairHitRatio());
		if (valueName == "contactFeatureHitRatio")
			return StringConverter<float>::convertToString(BlockBlockContact::contactFeatureHitRatio());
		if (valueName == "numLinkCalls")
			return StringConverter<int>::convertToString(world->getNumLinkCalls());
		if (valueName == "numHashNodes")
			return StringConverter<int>::convertToString(world->getNumHashNodes());
		if (valueName == "maxBucketSize")
			return StringConverter<int>::convertToString(world->getMaxBucketSize());
		// World +0x80 float (getter name provisional, see Blockers).
		if (valueName == "eThrottle")
			return StringConverter<float>::convertToString(world->getThrottlePercentage());
		if (valueName == "solverIterations")
			return StringConverter<int>::convertToString(world->getKernel().solverIterations());
		if (valueName == "matrixSize")
			return StringConverter<int>::convertToString(world->getKernel().matrixSize());

		int numGroupJobs = world->getKernel().numBodies();
		int numProjectileJobs = 0;

		if (valueName == "numBodies")
			return StringConverter<int>::convertToString(numGroupJobs + numProjectileJobs);
		if (valueName == "numLeafBodies")
			return StringConverter<int>::convertToString(world->getKernel().numLeafBodies());
		if (valueName == "numGroupJobs")
			return StringConverter<int>::convertToString(numGroupJobs);
		if (valueName == "numProjectileJobs")
			return StringConverter<int>::convertToString(numProjectileJobs);
		if (valueName == "numConstraints")
			return StringConverter<int>::convertToString(world->getKernel().numConnectors());
		if (valueName == "numPoints")
			return StringConverter<int>::convertToString(world->getKernel().numPoints());
		if (valueName == "percentConnectorsActive")
			return StringConverter<float>::convertToString(ContactConnector::percentConnectorsActive());
		if (valueName == "energyBody")
			return StringConverter<float>::convertToString(world->getKernel().bodyKineticEnergy());
		if (valueName == "energyConnector")
			return StringConverter<float>::convertToString(world->getKernel().connectorSpringEnergy());
		if (valueName == "energyTotal")
			return StringConverter<float>::convertToString(world->getKernel().totalKineticEnergy());

		return "?";
	}
}
#endif
