// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/variants/part-embedded
// 2008-06 RBX::RotateJoint members that read the native Primitive / Body (inactive): getChannelValue 00645af0,
// canBuildJoint 00645f60 and putInKernel 00646550. The other rows of the RotateJoint unit live in WorldJointRotate.cpp.
//
// Earlier batches took the donor v8world/RotateJoint.h with the donor Body (pv +0x88, wrong displacements); with
// NATIVE_PRIMITIVE_NATIVE_BODY the part-embedded Primitive.h no longer conflicts with v8world/Joints2008.h (same
// RotateJoint / MultiJoint / Joint fields and decorated names: rotateConnector +0xc0, MultiJoint +0x88..+0xbc,
// jointCoord0 +0x28 / jointCoord1 +0x58).
//
// The 2008 Body path (batch 16): NATIVE_PRIMITIVE_NATIVE_BODY makes the part-embedded Primitive.h reach
// native-headers/v8kernel/Body2008.h (pv +0x94) and IPipelined2008.h, so the unit takes v8world/Joints2008.h,
// v8kernel/Kernel2008.h (newPoint 005fb260) and v8kernel/Connector2008.h (whose switch half includes Body2008.h /
// Point2008.h / GeoPair2008.h). The donor RotateJoint inlines getAxlePrim / getHolePrim / getAxleId are in
// Joints2008.h.
#undef _RELEASEASSERT
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8world/Primitive.h"
#include "v8world/Joints2008.h"
#include "v8world/SurfaceData.h"
#include "v8world/Tolerance.h"
#include "v8kernel/Constants.h"
#include "v8kernel/Kernel2008.h"
#include "v8kernel/Connector2008.h"
#include "util/Face.h"
#include "util/Math.h"

namespace RBX
{
	// 00645af0: Matrix3ToNormalId 005ec310 (getAxleId), Primitive::getSurfaceData inline (SurfaceData::empty static
	// under guard 0097abd0), Controller slot 1 getValue, Constants::uiDt 006492f0 (folded), jump table on inputType.
	// Batch 16: on the native Body path the code bytes are unchanged, but prove.py reports "reference identity differs:
	// $LN13 (bound 00643689)": the jump-table label is bound from a foreign receipt
	// (work/native-client/reference-bindings-prove-prove-HumanoidState-1794711061.json, keyed by label name only).
	float RotateJoint::getChannelValue(int uiStepId)
	{
		NormalId axleId = getAxleId();   // Matrix3ToNormalId 005ec310 is called before the axle primitive +0xc is loaded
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

	// ROTATE is 6 (cmp eax, 6 at 00645f84 / 00645fa0; donor util/SurfaceType.h order). The core native
	// util/SurfaceType.h currently stops at GLUE (proposal filed), so the unit names the value locally.
	static const SurfaceType kRotateSurface = static_cast<SurfaceType>(6); // INFERRED: 00645f84 cmp eax, 6

	// 00645f60: surfaceTypeToJoint 00645e40.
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

			// Cross checks (006461af receiver f1 with center0, 006461ce receiver f0 with center1): the centre of each
			// face must lie in the extrusion of the other face.
			bool inExtrusion0 = f1.fuzzyContainsInExtrusion(center0, 0.05f);
			bool inExtrusion1 = f0.fuzzyContainsInExtrusion(center1, 0.05f);
			bool cond0 = s0 >= kRotateSurface && inExtrusion0;
			bool cond1 = s1 >= kRotateSurface && inExtrusion1;

			if (!cond0 && !cond1)
				return NULL;

			if (!cond0 || (cond1 && p1->getGridSize().sum() > p0->getGridSize().sum()))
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

	// 00646460 (placeholder func_00646460; only caller putInKernel 00646550 at its RotateConnector construction):
	// openrbx v8world/RotateJoint.cpp RotateJoint::getTorqueArmLength. Both grid sizes are copied from the
	// geometry (+0x9c, gridSize +4), getAxleId is Matrix3ToNormalId 005ec310 on jointCoord0 (+0x28) and the donor
	// getHoleId inline is normalIdOpposite 005ec180 of Matrix3ToNormalId on jointCoord1 (+0x58); the result is
	// scaled by 0.1f (0081e704).
	float RotateJoint::getTorqueArmLength()
	{
		G3D::Vector3 ownerSize = getAxlePrim()->getGeometry()->getGridSize();
		G3D::Vector3 otherSize = getHolePrim()->getGeometry()->getGridSize();

		NormalId axleId = getAxleId();
		// INFERRED: donor RotateJoint.h getHoleId inline (Joints2008.h does not declare it): 006464b8 / 006464be.
		NormalId holeId = normalIdOpposite(Matrix3ToNormalId(getJointCoord(1).rotation));

		int holeIndex0 = (holeId + 1) % 3;
		int holeIndex1 = (holeId + 2) % 3;

		float ownerMax = std::max(ownerSize[(axleId + 1) % 3], ownerSize[(axleId + 2) % 3]);
		float otherMax = std::max(otherSize[holeIndex0], otherSize[holeIndex1]);

		return std::min(ownerMax, otherMax) * 0.1f;
	}

	// 00646550: MultiJoint::putInKernel 00646970, Body::updatePV 00599360 (getCoordinateFrame inline, pv +0x94),
	// IPipelined::getKernel 00645850, Kernel::newPoint 005fb260, new PointToPointBreakConnector (0x1c, constructor
	// inline, vtable 0084ada8, Math::inf static), addToMultiJoint 00646980, getTorqueArmLength 00646460, new
	// RotateConnector (0x34, constructor 00606170) on getPoint(0) / getPoint(2) 006469d0.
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

			PointToPointBreakConnector* connector = new PointToPointBreakConnector(pAxleWorld, pHoleWorld, getJointK(), Math::inf());
			addToMultiJoint(pAxleWorld, pHoleWorld, connector);
		}

		if (getJointType() == ROTATE_P_JOINT || getJointType() == ROTATE_V_JOINT)
		{
			G3D::Vector3 center0 = cAxleWorld.translation;
			G3D::Vector3 perp = cAxleWorld.rotation.getColumn(0);
			G3D::Vector3 marker0 = perp * 10.0f + center0;

			Point* pMarker0 = getKernel()->newPoint(b0, marker0);
			Point* pMarker1 = getKernel()->newPoint(b1, marker0);

			RotateConnector* connector = new RotateConnector(getPoint(0), getPoint(2), pMarker0, pMarker1, getJointK(), getTorqueArmLength());
			rotateConnector = connector;
			addToMultiJoint(pMarker0, pMarker1, connector);
		}
	}
}
