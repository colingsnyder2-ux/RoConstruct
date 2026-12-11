// 2008-06 native RBX::Rocket control path (inactive): onEvent 00632e10 (Listener<RunService, Stepped> slot 0, `this`
// is the Listener subobject at +0x138), computeForce 0062fc00 and turn 0062e530, plus the BodyMover computeForce slots
// that read the 2008 Body (BodyPosition 00630140, BodyVelocity 006302d0, BodyAngularVelocity 00630420, BodyForce
// 00630570, BodyThrust 00630610). Same original unit as native-classes/Rocket.cpp / BodyMovers.cpp
// (0062e090..00633101), so it uses the BodyMovers.cpp profile (part-embedded PartInstance.h). Donor tools/rbxgs
// v8datamodel/Gyro.cpp. onGoalChanged 0062e0f0 is already inline in native-headers/v8datamodel/Rocket.h (not
// duplicated here).
// Batch 15: this unit defines NATIVE_PRIMITIVE_NATIVE_BODY, so the part-embedded Primitive.h and v8kernel/Connector2008.h
// (through BodyMovers.h -> v8kernel/Connector.h) reach native-headers/v8kernel/Body2008.h (root +0x10, cofm +0x28,
// simBody +0x2c, moment +0x68, mass +0x8c, pv +0x94; SimBody force +0x84 / torque +0x90) instead of the donor Body.
// The computeForce slots were placed here while BodyMovers.cpp had to stay on the donor Body (Kernel2008.h lacked
// insertConnector2ndPass 005fad50 / removeConnector2ndPass 005fad80). Since batch 16 BodyMovers.cpp also defines
// NATIVE_PRIMITIVE_NATIVE_BODY, so the slots could move back there (consolidation only).
// Byte-exact (batch 15): BodyVelocity 006302d0, BodyAngularVelocity 00630420, and the Body2008.h COMDATs they pull in.
// PARKED (x87 / stack-slot near misses, donor shapes kept; trials in the batch 15 result):
//   BodyPosition 00630140: equal size; donor `pAccel = pAccel + vel * -kD` differs first in the -kD product operand
//     order (insn 53); `pAccel += vel * -kD` fixes that but keeps the sum in pAccel's slot (target stores it to a new
//     slot +0x20); `(pAccel + vel * -kD) * mass` evaluates getBranchMass first; a named `accel` local is as the donor.
//   BodyForce 00630570: equal size; only the inline SimBody::accumulateForceCofm fadd operand order differs (target
//     `fld force +0x148; fadd simBody->force`); a `body` local with getRoot at the call loads root after the release.
//   BodyThrust 00630610: the first vectorToWorldSpace keeps the Matrix3 * Vector3 kProd zero stores and takes the lower
//     stack slot (target: no zero stores, worldForce at +0x20 above worldPos +0x14); a single-expression call computes
//     pointToWorldSpace first, a named worldForce with an inline worldPos temporary still zero-stores.
//   Rocket::turn 0062e530: equal size (992 B); differs only in the angVelBody row sums (target e02*vz + e01*vy first)
//     and the inline accumulateTorque fadd operand order.
//     Verified again (2008-11-17): the standalone donor Gyro.cpp stubs (own G3D Matrix3 operator* double row sum
//     (p2+p1)+p0 and Vector3 operator+= with a read barrier) are byte-IDENTICAL (992 B) but their stub Body/SimBody
//     references are 'unproven reference identity' (updatePV 00599360, SimBody::update 00658d20) so prove.py rejects
//     them; with the real headers the only diffs are exactly those two inline shapes (Matrix3 * Vector3 row order at
//     0062e783 and SimBody::accumulateTorque `fld torque; fadd added` at 0062e8c0). Fix needs additive header edits
//     (G3D Matrix3::operator*, Body2008.h SimBody::accumulateTorque), not done: shared by exact BodyGyro rows.
//   Rocket::computeForce 0062fc00: same calls and shape; the frame is 0xc bytes smaller than the target (one Vector3
//     temporary fewer) and the maxSpeed block's fsub operand order differs.
//     Batch 23 (rejected, no change at all: 1223 B, same diff): a separate `maxVelocity = dir * maxSpeed` local instead of
//     reassigning pAccel; a named `lowForce = low * mass` before `/ dt`. Target slots: force +0x14, pAccel +0x20, low
//     +0x2c, targetDir +0x38; the low*mass temporary +0x44 and its quotient +0x50 sit above them, where the candidate
//     packs the product into pAccel's dead slot. Other diffs: `fld st(0); fmulp st(4)` (kThrustP) and the dot sum order.
//   BodyPosition 00630140, batch 23 (rejected): `Vector3 accel = vel * -kD + pAccel` (396 B) loses the -kD product
//     order again (insn 53, `fld st(0); fmul vel.x`) as well as the mass products.
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8datamodel/Rocket.h"
#include "v8datamodel/PartInstance.h"
#include "util/Math.h"

namespace RBX
{
	// 0062fae0 (Listener<RunService, Stepped> slot 0; `this` is the Listener subobject at +0x138): world +0x13c,
	// weak_ptr<PartInstance>::lock 005cab00 on part +0x140 (twice), preventBodySleep (Instance slot 16), then
	// World::ticklePrimitive 005e9410 (native v8world/World2008.h) with the embedded Primitive (PartInstance +0x228) and 1.
	// Donor tools/rbxgs v8datamodel/Gyro.cpp with the 2008 weak_ptr part (mined analog roc_unit_e3d64f543a38d6a9).
	// Batch 28: this unit now puts native-headers/engine-world first, so part-embedded v8datamodel/PartInstance.h reaches
	// the 2008 engine-world v8world/World.h, which declares ticklePrimitive(Primitive*, int) 005e9410 (`ret 8`).
	void BodyMover::onEvent(const RunService* source, Stepped event)
	{
		if (world && part.lock() && preventBodySleep())
			world->ticklePrimitive(part.lock()->getPrimitive(), true);
	}

	// 00632e10: BodyMover::onEvent 0062fae0, then weak_ptr<PartInstance>::lock 005cab00 on part +0x140 (twice),
	// PartInstance::getCoordinateFrame 00598cb0, CoordinateFrame::pointToWorldSpace 004766a0 for the target,
	// SignalDescriptor::findSignalInstance 0056b620 and signal0::operator() 004b5950 (event_ReachedTarget 0097c81c).
	void Rocket::onEvent(const RunService* source, Stepped event)
	{
		BodyMover::onEvent(source, event);

		if (world && part.lock() && active && !firedEvent)
		{
			G3D::Vector3 pos = part.lock()->getCoordinateFrame().translation;
			G3D::Vector3 targetWorld = target.get() ? target->getCoordinateFrame().pointToWorldSpace(targetOffset) : targetOffset;
			pos = pos - targetWorld;
			if (pos.squaredMagnitude() <= targetRadius * targetRadius)
			{
				Rocket::event_ReachedTarget.fire(this);
				firedEvent = true;
			}
		}
	}

	// 0062e530 (called by computeForce 0062fc00, `ret 0xc`): Body::updatePV 00599360, Matrix3::transpose 00513510 and
	// Matrix3 * Vector3 00476580 (CoordinateFrame::vectorToObjectSpace) into the return slot, the inline
	// Body::getBranchTorque (root +0x10 -> simBody +0x2c -> torque +0x90, else the Vector3::zero() static 0096f044),
	// the inline Body::getBranchIBodyV3 (Cofm::getMoment 00660170 or moment +0x68, Matrix3 copy 00513220,
	// Math::toDiagonal 005ddbb0) and the inline Body::accumulateTorque (SimBody::update 00658d20 when dirty).
	// Donor tools/rbxgs v8datamodel/Gyro.cpp Rocket::turn.
	G3D::Vector3 Rocket::turn(Body* body, const G3D::Vector3& targetDir)
	{
		G3D::Vector3 targetObjectSpace = body->getCoordinateFrame().vectorToObjectSpace(targetDir);

		Body* root = body->getRoot();
		G3D::Vector3 oldTorqueWorld = root->getBranchTorque();

		float desiredTorqueX = targetObjectSpace.y * root->getBranchIBodyV3().x * kTurnP;
		float desiredTorqueY = -(targetObjectSpace.x * root->getBranchIBodyV3().y * kTurnP);

		G3D::Vector3 torqueBody = body->getCoordinateFrame().vectorToObjectSpace(oldTorqueWorld);

		if (fabs(desiredTorqueX - torqueBody.x) < root->getBranchIBodyV3().x * maxTorque.x)
			torqueBody.x = desiredTorqueX;
		else
			torqueBody.x += desiredTorqueX;

		if (fabs(desiredTorqueY - torqueBody.y) < root->getBranchIBodyV3().y * maxTorque.y)
			torqueBody.y = desiredTorqueY;
		else
			torqueBody.y += desiredTorqueY;

		G3D::Vector3 angVelBody = body->getCoordinateFrame().vectorToObjectSpace(body->getVelocity().rotational);
		torqueBody.x -= (root->getBranchIBodyV3().x * angVelBody.x) * kTurnD;
		torqueBody.y -= (root->getBranchIBodyV3().y * angVelBody.y) * kTurnD;

		G3D::Vector3 addedTorque = body->getCoordinateFrame().vectorToWorldSpace(torqueBody) - oldTorqueWorld;
		root->accumulateTorque(addedTorque);

		return targetObjectSpace;
	}

	// 0062fc00 (Connector slot 1; `this` is the Connector subobject at +0x130): active +0x148, weak_ptr<PartInstance>::
	// lock 005cab00 on part +0x140, then the Body* at PartInstance +0x2c8; PartInstance::getCoordinateFrame 00598cb0 /
	// CoordinateFrame::pointToWorldSpace 004766a0 for the target, Cofm::getMass 0065ff10 (inline getBranchMass),
	// Math::fixDenorm 005dd940, Vector3::clamp 004a6100, Body::accumulateForceAtBranchCofm 0062e140 (out-of-line
	// COMDAT), Vector3::direction 00518740 and turn 0062e530. Donor tools/rbxgs v8datamodel/Gyro.cpp
	// Rocket::computeForce (part.lock() for the 2008 weak_ptr part).
	void Rocket::computeForce(const float dt, bool throttling)
	{
		if (!active)
			return;

		Body* body = part.lock()->getPrimitive()->getBody();

		G3D::Vector3 targetPos = target.get() ? target->getCoordinateFrame().pointToWorldSpace(targetOffset) : targetOffset;
		G3D::Vector3 targetDelta = targetPos - body->getCoordinateFrame().translation;
		G3D::Vector3 targetDir = targetDelta.direction();
		G3D::Vector3 pAccel = targetDelta * kThrustP;
		Body* root = body->getRoot();

		G3D::Vector3 force = pAccel * root->getBranchMass();

		if (root->getVelocity().linear.squaredMagnitude() > maxSpeed * maxSpeed)
		{
			G3D::Vector3 dir = root->getVelocity().linear.direction();
			float dotProduct = dir.dot(force);
			if (dotProduct > 0.0f)
			{
				force -= dir * dotProduct;
				pAccel = dir * maxSpeed;
				G3D::Vector3 low = root->getVelocity().linear - pAccel;
				force -= (low * root->getBranchMass()) / dt;
			}
		}

		G3D::Vector3 adjustedVelocity = (root->getBranchMass() * kThrustD) * root->getVelocity().linear;
		force -= adjustedVelocity;

		force -= body->getBranchForce();

		Math::fixDenorm(force);

		force = force.clamp(G3D::Vector3(-maxThrust, -maxThrust, -maxThrust), G3D::Vector3(maxThrust, maxThrust, maxThrust));

		root->accumulateForceAtBranchCofm(force);

		G3D::Vector3 unitForce = force.squaredMagnitude() > 0.000001f ? force.fastDirection() : G3D::Vector3::zero();
		G3D::Vector3 forceCartoon = unitForce * (1.0f - cartoonFactor);
		G3D::Vector3 newDirection = forceCartoon + (targetDir * cartoonFactor);
		turn(body, newDirection.direction());
	}

	// ---- BodyMover computeForce slots on the 2008 Body (Connector slot 1, `this` is the Connector subobject at
	// +0x130; each starts with weak_ptr<PartInstance>::lock 005cab00 on part +0x140 and reads the Body* at
	// PartInstance +0x2c8). Donor tools/rbxgs v8datamodel/Gyro.cpp; the 2008 bodies add the force at the root's branch
	// cofm (inline Body::accumulateForceAtBranchCofm: root +0x10 -> simBody +0x2c, SimBody::update 00658d20 when dirty,
	// force +0x84) instead of the donor accumulateForce(force, root translation).

	// 00630140: Body::updatePV 00599360 twice (getCoordinateFrame, getVelocity), Cofm::getMass 0065ff10 (inline
	// getBranchMass), Vector3::clamp 004a6100 into lastForce +0x168.
	// Batch 16 trials (parked): `Vector3 accel = vel * -kD; accel += pAccel; lastForce = accel * mass` is the closest
	// (396 B; the -kD products and the new +0x20 slot match, first divergence insn 75 0063022b: target `fld st(1); fmul
	// accel.y` mass-first, candidate `fld accel.y; fmul st(2)`); `mass * accel` gives the same; `pAccel = vel * -kD +
	// pAccel` is as the donor (insn 53).
	void BodyPosition::computeForce(const float dt, bool throttling)
	{
		Body* body = part.lock()->getPrimitive()->getBody();

		G3D::Vector3 pAccel = (position - body->getCoordinateFrame().translation) * kP;
		pAccel = pAccel + (body->getVelocity().linear * -kD);
		lastForce = pAccel * body->getRoot()->getBranchMass();
		lastForce = lastForce.clamp(-maxForce, maxForce);

		body->getRoot()->accumulateForceAtBranchCofm(lastForce);
	}

	// 006302d0: Body::updatePV 00599360 (getVelocity), Cofm::getMass 0065ff10, Vector3::clamp 004a6100 into lastForce
	// +0x164.
	void BodyVelocity::computeForce(const float dt, bool throttling)
	{
		Body* body = part.lock()->getPrimitive()->getBody();

		G3D::Vector3 pAccel = (velocity - body->getVelocity().linear) * kP;

		lastForce = pAccel * body->getRoot()->getBranchMass();
		lastForce = lastForce.clamp(-maxForce, maxForce);

		body->getRoot()->accumulateForceAtBranchCofm(lastForce);
	}

	// 00630420: as BodyVelocity on pv.velocity.rotational (+0xd0), clamped by maxTorque into lastTorque +0x164 and
	// added to SimBody torque +0x90 (inline Body::accumulateTorque).
	void BodyAngularVelocity::computeForce(const float dt, bool throttling)
	{
		Body* body = part.lock()->getPrimitive()->getBody();

		G3D::Vector3 pAccel = (angularVelocity - body->getVelocity().rotational) * kP;

		lastTorque = pAccel * body->getRoot()->getBranchMass();
		lastTorque = lastTorque.clamp(-maxTorque, maxTorque);

		body->getRoot()->accumulateTorque(lastTorque);
	}

	// 00630570: force +0x148 added at the branch cofm of the root (no updatePV).
	// Batch 27 (rejected): Body2008.h SimBody::accumulateForceCofm as `force = _force + force` loads all three
	// operands before the stores (fxch) here and breaks the exact COMDAT 0062e140; header kept as `force += _force`.
	// Only the x component's fadd operand order differs (target `fld [edi+0x18]; fadd [esi+0x84]`).
	void BodyForce::computeForce(const float dt, bool throttling)
	{
		Body* root = part.lock()->getPrimitive()->getBody()->getRoot();

		root->accumulateForceAtBranchCofm(force);
	}

	// 00630610: Body::updatePV 00599360 twice (vectorToWorldSpace / pointToWorldSpace of pv +0x94, translation +0xb8),
	// then the inline Body::accumulateForce (root +0x10 -> simBody +0x2c, SimBody::accumulateForce 00612fb0).
	// Batch 16 trial (rejected): a default-constructed worldForce assigned from vectorToWorldSpace (373 B, adds a second
	// zero-store block). The target's worldForce products equal the candidate's; only the Matrix3 * Vector3 kProd zero
	// stores and the slot (+0x20 above worldPos +0x14) differ.
	void BodyThrust::computeForce(const float dt, bool throttling)
	{
		Body* body = part.lock()->getPrimitive()->getBody();

		G3D::Vector3 worldForce = body->getCoordinateFrame().vectorToWorldSpace(force);
		G3D::Vector3 worldPos = body->getCoordinateFrame().pointToWorldSpace(location);
		body->accumulateForce(worldForce, worldPos);
	}
}

// 2008-06 native RBX::BodyGyro rows of the original BodyMovers unit (0062e090..00633101) that read 2008 Body fields
// (inactive): BodyGyro::computeOrientation 0062e910 and BodyGyro::computeBalance 0062ec40. BodyGyro::computeForce
// 006300d0 (their only caller) is in native-classes/BodyMovers.cpp.
//
// Batch 16: like native-classes/RocketControl.cpp, this unit defines NATIVE_PRIMITIVE_NATIVE_BODY, so the
// part-embedded Primitive.h and native-headers/v8datamodel/BodyMovers.h (-> v8kernel/Connector.h -> Connector2008.h)
// reach native-headers/v8kernel/Body2008.h (root +0x10, cofm +0x28, simBody +0x2c, moment +0x68, pv +0x94). The
// unit-local Connector / BodyMover / BodyGyro redeclarations of earlier batches are gone.
// Body::getBranchIBodyV3 (0062e100) and Body::getBranchTorque (0062e2e0) are now public inline members of
// native-headers/v8kernel/Body2008.h (donor tools/rbxgs v8kernel/Body.h shapes). With them computeOrientation 0062e910
// and the out-of-line COMDATs 0062e100 / 0062e2e0 / Body::accumulateTorque 006060b0 are prove.py inactive_exact
// (batch 12); computeBalance 0062ec40 stays parked (x87 scheduling, see below).
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8datamodel/BodyMovers.h"
#include <G3D/g3dmath.h>

namespace RBX
{
	// 0062e910: donor tools/rbxgs Gyro.cpp BodyGyro::computeOrientation.
	void BodyGyro::computeOrientation(Body* body)
	{
		if (G3D::fuzzyEq(maxTorque.y, 0.0f))
			return;

		Body* root = body->getRoot();

		G3D::Vector3 oldTorqueWorld = root->getBranchTorque();

		G3D::Vector3 localZNegAxis = body->getCoordinateFrame().vectorToObjectSpace(cframe.lookVector());

		float desiredTorqueY = -(root->getBranchIBodyV3().y * localZNegAxis.x * kP);

		G3D::Vector3 torqueBody = body->getCoordinateFrame().vectorToObjectSpace(oldTorqueWorld);

		if (fabs(desiredTorqueY - torqueBody.y) < root->getBranchIBodyV3().y * maxTorque.y)
			torqueBody.y = desiredTorqueY;
		else
			torqueBody.y = torqueBody.y + desiredTorqueY;

		G3D::Vector3 angVelBody = body->getCoordinateFrame().vectorToObjectSpace(body->getVelocity().rotational);
		torqueBody.y = torqueBody.y - kD * root->getBranchIBodyV3().y * angVelBody.y;

		G3D::Vector3 addedTorque = body->getCoordinateFrame().vectorToWorldSpace(torqueBody) - oldTorqueWorld;

		root->accumulateTorque(addedTorque);
	}

	// 0062ec40: donor tools/rbxgs Gyro.cpp BodyGyro::computeBalance.
	void BodyGyro::computeBalance(Body* body)
	{
		if (G3D::fuzzyEq(maxTorque.x, 0.0f) && G3D::fuzzyEq(maxTorque.z, 0.0f))
			return;

		Body* root = body->getRoot();
		G3D::Vector3 oldTorqueWorld = root->getBranchTorque();
		G3D::Vector3 localYAxis = body->getCoordinateFrame().vectorToObjectSpace(cframe.upVector());
		float desiredTorqueX = root->getBranchIBodyV3().x * localYAxis.z * kP;
		float desiredTorqueZ = -(root->getBranchIBodyV3().z * localYAxis.x * kP);

		G3D::Vector3 torqueBody = body->getCoordinateFrame().vectorToObjectSpace(oldTorqueWorld);

		if (fabs(desiredTorqueX - torqueBody.x) < root->getBranchIBodyV3().x * maxTorque.x)
			torqueBody.x = desiredTorqueX;
		else
			torqueBody.x += desiredTorqueX;

		if (fabs(desiredTorqueZ - torqueBody.z) < root->getBranchIBodyV3().z * maxTorque.z)
			torqueBody.z = desiredTorqueZ;
		else
			torqueBody.z += desiredTorqueZ;

		G3D::Vector3 angVelBody = body->getCoordinateFrame().vectorToObjectSpace(body->getVelocity().rotational);
		// Parked: 1136 bytes, first divergence at 0062ef27 (x87 scheduling only). The target loads kD first
		// ((kD * I.x) * angVelBody.x) and orders the angVelBody row as m01*y + m02*z + m00*x; every form tried compiles
		// to (I.x * angVelBody.x) * kD with m02*z first: `(I * a) * kD` (donor), `x = x - kD * I * a`,
		// `-= kD * (I * a)`, `-= kD * I * a`. Batch 27 (rejected): defining computeBalance before computeOrientation
		// (unit order) leaves the diff unchanged (insn 238). Every remaining diff is a mirrored commutative x87 operand
		// (row sums, the kD product, the inline SimBody::accumulateTorque fadd), the same mirror as Rocket::turn 0062e530.
		torqueBody.x -= (root->getBranchIBodyV3().x * angVelBody.x) * kD;
		torqueBody.z -= (root->getBranchIBodyV3().z * angVelBody.z) * kD;

		G3D::Vector3 addedTorque = body->getCoordinateFrame().vectorToWorldSpace(torqueBody) - oldTorqueWorld;

		root->accumulateTorque(addedTorque);
	}
}

// 0062e290 ?abort@Rocket@RBX@@QAEXXZ: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
void RBX::Rocket::abort()
{
    active = (char)0;
}

extern "C" char g_008470e4[];
extern "C" char g_008470f0[];
extern "C" char g_0084710c[];
extern "C" char g_0084711c[];
extern "C" char g_0084712c[];
extern "C" char g_0084713c[];
extern "C" char g_0084714c[];
extern "C" char g_0084715c[];
extern "C" char g_0084716c[];
extern "C" char g_00847174[];
extern "C" char g_0084717c[];
extern "C" char g_0084718c[];

// INFERRED: no class header was available, so a file-local layout type stands in for the derived BodyMover object.
struct Local_0062f800 {
    volatile unsigned int data[82];
};

// RBX::BodyMover::BodyMover(const char*) at 0x0062e320 (thiscall)
extern "C" void __fastcall fn_0062e320(Local_0062f800* self, int unusedEdx, const char* name);

extern "C" Local_0062f800* __fastcall fn_0062f800(Local_0062f800* self, int unusedEdx, const char* name)
{
    // Forward the incoming edx so the compiler emits no extra register setup before the call.
    fn_0062e320(self, unusedEdx, name);
    self->data[0x000 / 4] = (unsigned)g_0084718c;
    self->data[0x010 / 4] = (unsigned)g_0084717c;
    self->data[0x014 / 4] = (unsigned)g_00847174;
    self->data[0x020 / 4] = (unsigned)g_0084716c;
    self->data[0x024 / 4] = (unsigned)g_0084715c;
    self->data[0x044 / 4] = (unsigned)g_0084714c;
    self->data[0x064 / 4] = (unsigned)g_0084713c;
    self->data[0x084 / 4] = (unsigned)g_0084712c;
    self->data[0x0a4 / 4] = (unsigned)g_0084711c;
    self->data[0x0c4 / 4] = (unsigned)g_0084710c;
    self->data[0x130 / 4] = (unsigned)g_008470f0;
    self->data[0x138 / 4] = (unsigned)g_008470e4;
    return self;
}

#include <math.h>

// INFERRED: G3D Vector3::isZero() -> fuzzyEq(squaredMagnitude(), 0.0f)
namespace G3D {
    double eps(double a, double b);
}

extern "C" bool __fastcall fn_006662f0(const float* self, int unusedEdx)
{
    float sq = self[0] * self[0] + self[1] * self[1] + self[2] * self[2];
    double d = sq;
    return (d == 0.0) || (fabs(d - 0.0) <= G3D::eps(d, 0.0));
}

// 005c2920 ?create@Creator@?$FactoryProduct@VRocket@RBX@@VBodyMover@2@$1?sRocket@2@3PADA@RBX@@UBE?AV?$shared_ptr@VObject@RBX@@@boos: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "util/Object.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Rocket, RBX::BodyMover, RBX::sRocket>::Creator::create() const;

#include "v8datamodel/Sky.h"

// The native map places Sky's atexit thunk at 0x007ffa70.
// The supplied 0x008007d0 disassembly uses Rocket::prop_targetRadius storage.
// This definition emits the requested Sky symbol.

RBX::Reflection::BoundProp<RBX::TextureId, 1> RBX::Sky::prop_SkyRt(
    "SkyboxRt", "Appearance", &RBX::Sky::skyRt,
    RBX::Reflection::PropertyDescriptor::STANDARD);

// 005c1a00 ??$create@VBodyGyro@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VBodyGyro@RBX@@@boost@@XZ: explicit template instantiation (template_instances.py, byte-proved standalone)

template boost::shared_ptr<RBX::BodyGyro> RBX::Creatable<RBX::Instance>::create<RBX::BodyGyro>();

// 005c1ee0 ??$create@VBodyThrust@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VBodyThrust@RBX@@@boost@@XZ: explicit template instantiation (template_instances.py, byte-proved standalone)

template boost::shared_ptr<RBX::BodyThrust> RBX::Creatable<RBX::Instance>::create<RBX::BodyThrust>();

// INFERRED: the vendor version is `RBXASSERT(world==NULL); RBXASSERT(part==NULL);`. Under /DNDEBUG both asserts
// compile away, so the body is empty. The compiler generates the teardown: the vtable stores, the
// weak_ptr<PartInstance> release at +0x144, the Connector base vtable store and the Instance::~Instance call.
// INFERRED: the 2008 Body is selected the same way as in the sibling BodyMovers.cpp. That file also adds
// -I<headers>/part-embedded through its native-flags, which this file does not.
#define NATIVE_PRIMITIVE_NATIVE_BODY

namespace RBX
{
	BodyMover::~BodyMover()
	{
	}
}
