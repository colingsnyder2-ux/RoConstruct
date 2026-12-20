// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/variants/part-embedded /I{headers}/engine-world
// mm 2026-12-13: 2008-06 native RBX::BodyThrust::computeForce 00630610 alone. Replaces the n55 ThrustMimic.obj extract
// (rbxgs .i stand-in NativeThrust class compiled whole, NativeThrust -> BodyThrust same-length rename, .debug$F reloc
// zeroing). Flags and headers as RocketControl.cpp (same original unit 0062e090..00633101).
// The 355 B target shape (no kProd zero stores, worldForce slot above worldPos) needs SimBody::accumulateForce to be an
// inline body in this TU: with the native Body2008.h declaration-only member the same source gives the 371 B near miss
// (Gyro.cpp / RocketControl.cpp). The n55 extract was the only definer of the out-of-line COMDAT
// ?accumulateForce@SimBody@RBX@@ (167 B, n70 map 0058c5c0) that Point::forceToBody and others call; this unit now emits it.
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8datamodel/BodyMovers.h"
#include "v8datamodel/PartInstance.h"

namespace RBX
{
	// INFERRED: inline home. Donor tools/rbxgs v8kernel/SimBody.h defines accumulateForce in the class; the 2008 binary
	// calls an out-of-line copy (00612fb0), i.e. an inline body the compiler did not inline. Body as the donor.
	inline void SimBody::accumulateForce(const G3D::Vector3& _force, const G3D::Vector3& worldPos)
	{
		updateIfDirty();
		force += _force;
		torque += (worldPos - pv.position.translation).cross(_force);
	}

	void BodyThrust::computeForce(const float dt, bool throttling)
	{
		Body* body = part.lock()->getPrimitive()->getBody();

		G3D::Vector3 worldForce = body->getCoordinateFrame().vectorToWorldSpace(force);
		G3D::Vector3 worldPos = body->getCoordinateFrame().pointToWorldSpace(location);
		body->accumulateForce(worldForce, worldPos);
	}
}
