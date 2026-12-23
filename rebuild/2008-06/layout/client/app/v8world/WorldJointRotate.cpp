// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
