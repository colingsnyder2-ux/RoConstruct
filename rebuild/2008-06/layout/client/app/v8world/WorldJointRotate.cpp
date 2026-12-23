// =============================================================================
// WorldJointRotate.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/WorldJointRotate.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8world/Joints2008.h"
#include "v8world/World2008.h"
#include "v8kernel/Kernel2008.h"
#include "v8kernel/Connector2008.h"
#include "v8kernel/Constants.h"

namespace RBX
{
	RotateJoint::RotateJoint(Primitive* axlePrim, Primitive* holePrim, const G3D::CoordinateFrame& c0,
	                         const G3D::CoordinateFrame& c1)
		: MultiJoint(axlePrim, holePrim, c0, c1, 2),
		  rotateConnector(NULL)
	{
	}

	RotateJoint::RotateJoint()
		: MultiJoint(2),
		  rotateConnector(NULL)
	{
	}

	RotateJoint::~RotateJoint()
	{
	}

	void RotateJoint::removeFromKernel()
	{
		rotateConnector = NULL;
		MultiJoint::removeFromKernel();
	}

	inline float calculateIncrementRotatePJoint(float value, float currentGoal, int steps)
	{
		return (value - currentGoal) / steps;
	}

	void RotatePJoint::stepWorld()
	{
		RotateConnector* connector = rotateConnector;
		if (connector)
			connector->getKernelInput()->setGoalCalc(channelValue, calculateIncrementRotatePJoint);
	}

	void RotateVJoint::stepWorld()
	{
		RotateConnector* connector = rotateConnector;
		if (connector)
		{
			float perWorldStep = channelValue / (float)Constants::worldStepsPerUiStep();
			connector->getKernelInput()->setDelta(perWorldStep / (float)Constants::kernelStepsPerWorldStep());
		}
	}

	void DynamicRotateJoint::stepUi(int uiStepId)
	{
		channelValue = getChannelValue(uiStepId);
		if (channelValue != 0.0f)
		{
			World* world = getWorld();
			world->ticklePrimitive(getPrimitive(0), true);
			world->ticklePrimitive(getPrimitive(1), true);
		}
	}

	RotatePJoint::RotatePJoint(Primitive* axlePrim, Primitive* holePrim, const G3D::CoordinateFrame& c0,
	                           const G3D::CoordinateFrame& c1)
		: DynamicRotateJoint(axlePrim, holePrim, c0, c1)
	{
	}

	RotateVJoint::RotateVJoint(Primitive* axlePrim, Primitive* holePrim, const G3D::CoordinateFrame& c0,
	                           const G3D::CoordinateFrame& c1)
		: DynamicRotateJoint(axlePrim, holePrim, c0, c1)
	{
	}

	// unit-local pattern. INFERRED: 00645e59 `sub eax, 6` (ROTATE), 00645e65 `sub eax, 1` -> new 0xc8 with EH state 2

	RotateJoint* RotateJoint::surfaceTypeToJoint(SurfaceType surfaceType, Primitive* axlePrim, Primitive* holePrim,
	                                             const G3D::CoordinateFrame& c0, const G3D::CoordinateFrame& c1)
	{
		switch (surfaceType)
		{
		case ROTATE:
			return new RotateJoint(axlePrim, holePrim, c0, c1);
		case ROTATE_P:
			return new RotatePJoint(axlePrim, holePrim, c0, c1);
		case ROTATE_V:
			return new RotateVJoint(axlePrim, holePrim, c0, c1);
		default:
			return NULL;
		}
	}
}
