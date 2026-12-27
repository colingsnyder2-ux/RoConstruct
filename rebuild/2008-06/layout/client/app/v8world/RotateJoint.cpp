// RotateJoint.cpp
// Rotating joints: free hinge, powered and velocity motors driven by surface inputs.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8world/Joints2008.h"
#include "v8world/Primitive2008.h"
#include "v8world/World2008.h"
#include "v8world/Tolerance.h"
#include "v8kernel/Kernel2008.h"
#include "v8kernel/Connector2008.h"

namespace RBX
{
	RotateJoint::RotateJoint(
	    Primitive* axlePrim, Primitive* holePrim, const G3D::CoordinateFrame& c0, const G3D::CoordinateFrame& c1)
	    : MultiJoint(axlePrim, holePrim, c0, c1, 2), rotateConnector(NULL)
	{
	}

	RotateJoint::RotateJoint() : MultiJoint(2), rotateConnector(NULL) {}

	RotateJoint::~RotateJoint() {}

	void RotateJoint::removeFromKernel()
	{
		rotateConnector = NULL;
		MultiJoint::removeFromKernel();
	}

	// Passes the channel value to the connector as its goal.
	void RotatePJoint::stepWorld()
	{
		RotateConnector* connector = rotateConnector;
		if (connector)
			connector->getKernelInput()->setGoalCalc(channelValue);
	}

	// Converts the channel value to a per-kernel-step angle delta.
	void RotateVJoint::stepWorld()
	{
		RotateConnector* connector = rotateConnector;
		if (connector)
		{
			float perWorldStep = channelValue / (float)Constants::worldStepsPerUiStep();
			connector->getKernelInput()->setDelta(perWorldStep / (float)Constants::kernelStepsPerWorldStep());
		}
	}

	// Reads the input value and wakes both parts when it is nonzero.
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

	RotatePJoint::RotatePJoint(
	    Primitive* axlePrim, Primitive* holePrim, const G3D::CoordinateFrame& c0, const G3D::CoordinateFrame& c1)
	    : DynamicRotateJoint(axlePrim, holePrim, c0, c1)
	{
	}

	RotateVJoint::RotateVJoint(
	    Primitive* axlePrim, Primitive* holePrim, const G3D::CoordinateFrame& c0, const G3D::CoordinateFrame& c1)
	    : DynamicRotateJoint(axlePrim, holePrim, c0, c1)
	{
	}

	// Creates the joint class that matches the surface type.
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

	// Computes the joint's drive value from the axle surface's controller input and parameters.
	float RotateJoint::getChannelValue(int uiStepId)
	{
		NormalId axleId = getAxleId(); // Matrix3ToNormalId 005ec310 is called before the axle primitive +0xc is loaded
		const SurfaceData& axleSurface = getAxlePrim()->getSurfaceData(axleId);

		Controller* controller = getAxlePrim()->getController();

		float value = controller->getValue(axleSurface.inputType);
		float paramA = axleSurface.paramA;
		float paramB = axleSurface.paramB;

		float dt = Constants::uiDt() * uiStepId;

		switch (axleSurface.inputType)
		{
			case Controller::NO_INPUT:
				return 0.0;
			case Controller::CONSTANT_INPUT:
				return paramB;
			case Controller::SIN_INPUT:
				return sin(dt * paramB) * paramA;
			case Controller::LEFT_TRACK_INPUT:
				if (value < -0.1)
					return value * fabs(paramA);
				else if (value > 0.1)
					return value * fabs(paramB);
				return 0.0;
			case Controller::RIGHT_TRACK_INPUT:
				if (value < -0.1)
					return -(value * fabs(paramA));
				else if (value > 0.1)
					return -(value * fabs(paramB));
				return 0.0;
			default:
				if (value < -0.1)
					return -(value * paramA);
				else if (value > 0.1)
					return value * paramB;
				return 0.0;
		}
	}

	static const SurfaceType kRotateSurface = static_cast<SurfaceType>(6); // INFERRED: 00645f84 cmp eax, 6

	// Creates a rotate joint if two faces have rotate surfaces and line up.
	RotateJoint* RotateJoint::canBuildJoint(Primitive* p0, Primitive* p1, NormalId nId0, NormalId nId1)
	{
		SurfaceType s0 = p0->getSurfaceType(nId0);
		SurfaceType s1 = p1->getSurfaceType(nId1);
		if (!(s0 >= kRotateSurface || s1 >= kRotateSurface))
			return NULL;

		const G3D::CoordinateFrame& c0 = p0->getCoordinateFrame();
		const G3D::CoordinateFrame& c1 = p1->getCoordinateFrame();

		G3D::Vector3 n0 = Math::getWorldNormal(nId0, c0);
		G3D::Vector3 n1 = Math::getWorldNormal(nId1, c1);

		if (Math::angle(n0, -n1) > 0.025f)
			return NULL;

		Face f0 = p0->getFaceInWorld(nId0);
		Face f1 = p1->getFaceInWorld(nId1);

		if (Face::hasOverlap(f0, f1, 0.35f) && Face::overlapWithinPlanes(f0, f1, 0.05f))
		{
			G3D::Vector3 center0 = f0.center();
			G3D::Vector3 center1 = f1.center();

			bool inExtrusion0 = f1.fuzzyContainsInExtrusion(center0, 0.05f);
			bool inExtrusion1 = f0.fuzzyContainsInExtrusion(center1, 0.05f);
			bool cond0 = s0 >= kRotateSurface && inExtrusion0;
			bool cond1 = s1 >= kRotateSurface && inExtrusion1;

			if (!cond0 && !cond1)
				return NULL;

			if (!cond0 || (cond1 && p1->getGeometry()->getGridSize().sum() > p0->getGeometry()->getGridSize().sum()))
			{
				std::swap(nId0, nId1);
				std::swap(s0, s1);
				std::swap(p0, p1);
				std::swap(center0, center1);
				std::swap(n0, n1);
			}

			G3D::CoordinateFrame axleInP0 = p0->getFaceCoordInObject(nId0);
			G3D::Vector3 axlePtWorld = p0->getCoordinateFrame().pointToWorldSpace(axleInP0.translation);
			G3D::Vector3 axlePtInP1 = p1->getCoordinateFrame().pointToObjectSpace(axlePtWorld);

			NormalId oppNId1 = normalIdOpposite(nId1);
			G3D::CoordinateFrame holeInP1(normalIdToMatrix3(oppNId1), Math::toGrid(axlePtInP1, 0.1f));
			G3D::Vector3 holePtWorld = p1->getCoordinateFrame().pointToWorldSpace(holeInP1.translation);
			if (!Tolerance::pointsUnaligned(axlePtWorld, holePtWorld))
			{
				for (int i = 0; i < 2; i++)
				{
					float multiplier = i == 0 ? 1.0f : -1.0f;

					G3D::Vector3 ref0 = axlePtWorld - n0 * multiplier;
					G3D::Vector3 ref1 = holePtWorld + n1 * multiplier;
					if (Tolerance::pointsUnaligned(ref0, ref1))
						return NULL;
				}

				return surfaceTypeToJoint(s0, p0, p1, axleInP0, holeInP1);
			}
		}

		return NULL;
	}

	// Estimates the torque arm from the smaller of the two parts' cross sections.
	float RotateJoint::getTorqueArmLength()
	{
		G3D::Vector3 ownerSize = getAxlePrim()->getGeometry()->getGridSize();
		G3D::Vector3 otherSize = getHolePrim()->getGeometry()->getGridSize();

		NormalId axleId = getAxleId();
		NormalId holeId = normalIdOpposite(Matrix3ToNormalId(getJointCoord(1).rotation));

		int holeIndex0 = (holeId + 1) % 3;
		int holeIndex1 = (holeId + 2) % 3;

		float ownerMax = std::max(ownerSize[(axleId + 1) % 3], ownerSize[(axleId + 2) % 3]);
		float otherMax = std::max(otherSize[holeIndex0], otherSize[holeIndex1]);

		return std::min(ownerMax, otherMax) * 0.1f;
	}

	// Creates the connectors holding axle and hole together in the physics kernel.
	void RotateJoint::putInKernel(Kernel* _kernel)
	{
		MultiJoint::putInKernel(_kernel);

		Body* b0 = getAxlePrim()->getBody();
		Body* b1 = getHolePrim()->getBody();

		G3D::CoordinateFrame cAxleWorld = b0->getCoordinateFrame() * jointCoord0;
		G3D::CoordinateFrame cHoleWorld = b1->getCoordinateFrame() * jointCoord1;

		G3D::Vector3 vAxleWorld = cAxleWorld.rotation.getColumn(2);
		G3D::Vector3 vHoleWorld = cHoleWorld.rotation.getColumn(2);

		for (int i = 0; i < 2; i++)
		{
			float multiplier = i == 0 ? -1.0f : 1.0f;

			G3D::Vector3 pAxleWorldPos = vAxleWorld * multiplier + cAxleWorld.translation;
			G3D::Vector3 pHoleWorldPos = vHoleWorld * multiplier + cHoleWorld.translation;

			Point* pAxleWorld = getKernel()->newPoint(b0, pAxleWorldPos);
			Point* pHoleWorld = getKernel()->newPoint(b1, pHoleWorldPos);

			PointToPointBreakConnector* connector =
			    new PointToPointBreakConnector(pAxleWorld, pHoleWorld, getJointK(), Math::inf());
			addToMultiJoint(pAxleWorld, pHoleWorld, connector);
		}

		if (getJointType() == ROTATE_P_JOINT || getJointType() == ROTATE_V_JOINT)
		{
			G3D::Vector3 center0 = cAxleWorld.translation;
			G3D::Vector3 perp = cAxleWorld.rotation.getColumn(0);
			G3D::Vector3 marker0 = perp * 10.0f + center0;

			Point* pMarker0 = getKernel()->newPoint(b0, marker0);
			Point* pMarker1 = getKernel()->newPoint(b1, marker0);

			RotateConnector* connector =
			    new RotateConnector(getPoint(0), getPoint(2), pMarker0, pMarker1, getJointK(), getTorqueArmLength());
			rotateConnector = connector;
			addToMultiJoint(pMarker0, pMarker1, connector);
		}
	}
}
