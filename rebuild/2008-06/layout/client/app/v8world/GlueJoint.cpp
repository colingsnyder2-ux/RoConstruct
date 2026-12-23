// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/variants/part-embedded
// 2008-06 RBX::GlueJoint members that read the native Primitive / Body: the face constructor 00646cc0, canBuildJoint 00646f60 and
// putInKernel 00647190. The other rows of the GlueJoint unit (default constructor 00646b60, getMaxForce 00646c10,
//
// The 2008 Body path, as in RotateJointChannel.cpp: NATIVE_PRIMITIVE_NATIVE_BODY makes the part-embedded
// overlapInP0 +0xc0, overlapInP1 +0xf0, size 0x120, private static compatibleSurfaces), v8kernel/Kernel2008.h
// (newPoint 005fb260) and v8kernel/Connector2008.h (switch half: Body2008.h / Point2008.h / GeoPair2008.h).
#undef _RELEASEASSERT
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8world/Primitive2008.h"
#include "v8world/Joints2008.h"
#include "v8kernel/Kernel2008.h"
#include "v8kernel/Connector2008.h"
#include "util/Face.h"
#include "util/Math.h"
#include "v8kernel/Constants.h"
#include "util/Units.h"
#include "v8datamodel/Hopper.h"

namespace RBX
{
	// the two Faces zeroed (+0xc0 / +0xf0), Matrix3ToNormalId 005ec310 of jointCoord0 (+0x28) / jointCoord1 (+0x58),
	// normalIdOpposite 005ec180, Primitive::getFaceInObject 005e76f0, Face::toObjectSpace 00649af0 /
	// projectOverlapOnMe 00649f20 / snapToGrid 006497e0 (0.1f, 0081e704) / toWorldSpace 00649970.
	GlueJoint::GlueJoint(Primitive* p0, Primitive* p1, const G3D::CoordinateFrame& jointCoord0, const G3D::CoordinateFrame& jointCoord1)
		: MultiJoint(p0, p1, jointCoord0, jointCoord1, 4),
		  overlapInP0(),
		  overlapInP1()
	{
		NormalId nId0 = Matrix3ToNormalId(this->jointCoord0.rotation);
		Face face0inP0 = p0->getFaceInObject(nId0);

		NormalId nId1 = normalIdOpposite(Matrix3ToNormalId(this->jointCoord1.rotation));
		Face face1inP1 = p1->getFaceInObject(nId1);

		Face face0inJoint0 = face0inP0.toObjectSpace(jointCoord0);
		Face face1inJoint1 = face1inP1.toObjectSpace(jointCoord1);

		Face overlapInJoint0 = face0inJoint0.projectOverlapOnMe(face1inJoint1);
		overlapInJoint0.snapToGrid(0.1f);

		this->overlapInP0 = overlapInJoint0.toWorldSpace(jointCoord0);
		this->overlapInP1 = overlapInJoint0.toWorldSpace(jointCoord1);
	}

	// No address of its own: inlined into canBuildJoint 00646f60 (00646f93..00646fb1 read surfaceType +0xb8 + 4 * nId
	bool GlueJoint::compatibleSurfaces(Primitive* p0, Primitive* p1, NormalId nId0, NormalId nId1)
	{
		SurfaceType s0 = p0->getSurfaceType(nId0);
		SurfaceType s1 = p1->getSurfaceType(nId1);
		return s0 == GLUE || s1 == GLUE;
	}

	// 00646f60: compatibleSurfaces inline (surfaceType +0xb8 == GLUE), canBuildJointLoose 00645590, getFaceInWorld
	// 005e81b0, Face::projectOverlapOnMe 00649f20 / toObjectSpace 00649af0 / snapToGrid 006497e0 / toWorldSpace
	// 00649970 / cornersAligned 006498b0, getFaceCoordInObject 005e7680, Math::snapToGrid 005deed0, new 0x120 and the
	// face constructor 00646cc0.
	// Not exact: 559 B both, the only difference is the GLUE constant (00646fa4 / 00646fa9 `cmp eax, 1` /
	// STUDS, INLET, SPAWN_deprecated, ROTATE ...; RotateJoint::canBuildJoint 00645f84 tests `>= 6` = ROTATE), but the
	// IDENTICAL (559 B). Blocked on the util/SurfaceType.h owner (proposal).
	GlueJoint* GlueJoint::canBuildJoint(Primitive* p0, Primitive* p1, NormalId nId0, NormalId nId1)
	{
		if (!compatibleSurfaces(p0, p1, nId0, nId1) || !canBuildJointLoose(p0, p1, nId0, nId1))
			return NULL;

		Face f0 = p0->getFaceInWorld(nId0);
		Face f1 = p1->getFaceInWorld(nId1);

		Face overlapOn0 = f0.projectOverlapOnMe(f1);
		Face overlapOn1 = f1.projectOverlapOnMe(f0);

		Face offsetInP0 = overlapOn0.toObjectSpace(p0->getCoordinateFrame());
		Face offsetInP1 = overlapOn1.toObjectSpace(p1->getCoordinateFrame());

		offsetInP0.snapToGrid(0.1f);
		offsetInP1.snapToGrid(0.1f);

		Face offset0World = offsetInP0.toWorldSpace(p0->getCoordinateFrame());
		Face offset1World = offsetInP1.toWorldSpace(p1->getCoordinateFrame());

		if (!Face::cornersAligned(offset0World, offset1World, 0.05f))
			return NULL;

		G3D::CoordinateFrame jointCoord0 = p0->getFaceCoordInObject(nId0);
		G3D::CoordinateFrame jointCoord0InWorld = p0->getCoordinateFrame() * jointCoord0;
		G3D::CoordinateFrame jc0InP1 = p1->getCoordinateFrame().toObjectSpace(jointCoord0InWorld);
		G3D::CoordinateFrame jointCoord1 = Math::snapToGrid(jc0InP1, 0.1f);

		return new GlueJoint(p0, p1, jointCoord0, jointCoord1);
	}

	// 00647190: MultiJoint::putInKernel 00646970, Matrix3ToNormalId 005ec310, Body::updatePV 00599360 (getPV inline,
	// pv +0x94), Face::operator[] 00476570, IPipelined::getKernel 00645850, Kernel::newPoint 005fb260, new
	// NormalBreakConnector (0x20, constructor inline, vtable 0084ae5c), getJointK 00646af0, getMaxForce 00646c10,
	// addToMultiJoint 00646980.
	// PARKED (x87 operand order). On the 2008 Body path (pv +0x94, translation +0xb8) every displacement
	// matches and the size is 580 B both; the first divergence is insn 32 (006471f9): every x87 product of the two
	// inline pointToWorldSpace blocks loads its operands in the opposite order (target `fld [esi + 0x98]; fmul [eax + 4]`,
	// displacements +0x8c/+0xac), without /fp:fast (632 bytes, worse), getCoordinateFrame() for getPV().position (same
	// diff). (rejected): the whole original GlueJoint unit in one file (default constructor 00646b60 and
	// getMaxForce 00646c10 defined ahead of these bodies, as in the original object order) leaves the diff unchanged
	// (580 B, insn 32), so the commutative x87 operand order is not driven by the unit's function order.
}

// Rows of the GlueJoint unit (00646b60..00647190): the default
// constructor 00646b60, getMaxForce 00646c10 and the scalar deleting destructor 00646ca0 (vtable 0084ae7c is emitted
// here). The face constructor 00646cc0, canBuildJoint 00646f60 and putInKernel 00647190 need the native Primitive /
// Body and are not part of this unit yet.

namespace RBX
{
	// 00646b60
	GlueJoint::GlueJoint()
		: MultiJoint(4),
		  overlapInP0(),
		  overlapInP1()
	{
	}

	// 00646c10: Face::size inline, Constants::getKmsMaxJointForce 00649670, Units::kmsForceToRbx 006601b0.
	float GlueJoint::getMaxForce()
	{
		G3D::Vector2 size = overlapInP0.size();
		return Units::kmsForceToRbx(Constants::getKmsMaxJointForce(size.x, size.y));
	}
}

template void RBX::Name::callDoDeclare<RBX::sLegacyHopperService>();

#undef _RELEASEASSERT
#define NATIVE_PRIMITIVE_NATIVE_BODY

namespace RBX
{
	// INFERRED: codegen analog. The first point is the CoordinateFrame::pointToWorldSpace expression written out in a
	// force-inlined helper (the extract's shape): with pointToWorldSpace for both points every x87 product loads its
	// operands in the opposite order (GlueJointKernel.cpp PARKED note, insn 32).
	__forceinline G3D::Vector3 gluePointWorld(const G3D::CoordinateFrame& f, const G3D::Vector3& v)
	{
		return G3D::Vector3(
			f.rotation[0][0] * v[0] + f.rotation[0][1] * v[1] + f.rotation[0][2] * v[2] + f.translation[0],
			f.rotation[1][0] * v[0] + f.rotation[1][1] * v[1] + f.rotation[1][2] * v[2] + f.translation[1],
			f.rotation[2][0] * v[0] + f.rotation[2][1] * v[1] + f.rotation[2][2] * v[2] + f.translation[2]);
	}

	void GlueJoint::putInKernel(Kernel* _kernel)
	{
		MultiJoint::putInKernel(_kernel);

		Body* b0 = getPrimitive(0)->getBody();
		Body* b1 = getPrimitive(1)->getBody();

		NormalId nId0 = Matrix3ToNormalId(jointCoord0.rotation);

		for (int i = 0; i < 4; ++i)
		{
			G3D::Vector3 p0World = gluePointWorld(b0->getPV().position, overlapInP0[i]);
			G3D::Vector3 p1World = b1->getPV().position.pointToWorldSpace(overlapInP1[i]);

			Point* p0 = getKernel()->newPoint(b0, p0World);
			Point* p1 = getKernel()->newPoint(b1, p1World);

			NormalBreakConnector* connector = new NormalBreakConnector(p0, p1, getJointK(), getMaxForce(), nId0);
			addToMultiJoint(p0, p1, connector);
		}
	}
}
