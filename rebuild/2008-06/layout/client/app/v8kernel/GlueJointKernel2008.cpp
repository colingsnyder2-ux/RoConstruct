// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/variants/part-embedded
// mm 2026-12-13: 2008-06 native RBX::GlueJoint::putInKernel 00647190 alone. Replaces the n55 KernelMimic.obj extract
// (rbxgs .i with NativePrimitiveBodyView / NativeBodyPVView stand-ins, .debug$F reloc zeroing). That extract called
// ?updatePV@NativeBodyPVView, which KernelGetPVStub.cpp defines EMPTY, so the shipped body skipped Body::updatePV 00599360.
// This unit calls the real Body::updatePV through Body2008.h getPV(). Flags and headers as GlueJointKernel.cpp.
#undef _RELEASEASSERT
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8world/Primitive.h"
#include "v8world/Joints2008.h"
#include "v8kernel/Kernel2008.h"
#include "v8kernel/Connector2008.h"
#include "util/Face.h"
#include "util/Math.h"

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
