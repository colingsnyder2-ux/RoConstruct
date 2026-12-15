// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast
// 00667a40 hand-written unit (needs unit-local Connector; body from RunningBaseForce.cpp)
#include <G3D/Vector3.h>
#include <G3D/g3dmath.h>
#include <algorithm>
#include "util/Velocity.h"
#include "v8kernel/Body2008.h"
#include "v8world/Primitive2008.h"
#include "v8kernel/KernelIndex.h"
#include "humanoid/HumanoidStates1.h"
#include "humanoid/HumanoidStates2.h"

// Unit-local Connector, exactly as native-headers/v8kernel/Connector2008.h declares it (that header reaches the donor
// v8kernel/Body.h, which cannot share this unit with Body2008.h: C2011). Same pattern as BodyGyro.cpp; selected in
// Humanoid2008.h by NATIVE_HUMANOID_UNIT_CONNECTOR. No Connector or Humanoid vtable is emitted here.
namespace RBX
{
	class Body;

	class Connector : public KernelIndex
	{
	public:
		Connector() {}
		__declspec(noinline) int& getKernelIndex() { return kernelIndex; }
		virtual ~Connector() {}                                         // slot 0 (??_G 006062c0)
		virtual void computeForce(const float dt, bool throttling) = 0; // slot 1
		virtual bool canThrottle() const                                // slot 2 (00565950)
		{
			return true;
		}
		virtual bool getBroken()                                        // slot 3 (0060a2f0)
		{
			return false;
		}
		virtual Body* getBody(int i) = 0;                               // slot 4 (analog name)
		virtual float potentialEnergy()                                 // slot 5 (005e72c0)
		{
			return 0;
		}
	};
}

#define NATIVE_HUMANOID_UNIT_CONNECTOR
#include "humanoid/Humanoid2008.h"
#include "AppUnit664/HumanoidForceLimits.h"

namespace RBX
{
namespace HUMAN
{
// Freefall::onComputeForce 006675d0 moved back to HumanoidStates2.cpp in batch 15 (that unit now reaches Body2008.h
// through NATIVE_PRIMITIVE_NATIVE_BODY). Jumping::onComputeForce 00667a40 stays here: it calls Flying::onComputeForce
// 0070bdf0 directly, and HumanoidStates2.cpp defines Flying's empty body, which makes the compiler drop that call.
// 00667a40: Flying::onComputeForce 0070bdf0 called directly; flag11 (+0x11) set when there is no root body or the
// jump force (50.0f [0084ced4] - pv.velocity.linear.y +0xc8) * 5000.0f [0084ced0] is not positive. With a floor
// primitive (00643d30 called twice): floor root = primitive body +0xa0 -> root +0x10; std::min of the two branch masses
// (floor's evaluated first); the lift above getBranchForce 0062e2a0 .y goes to accumulateForceAtBranchCofm 0062e140 and
// the negated lift to the floor root (inline accumulateForce, SimBody::accumulateForce 00612fb0) at floorTouchInWorld.
// PARKED near miss (batch 13, 337 bytes = target size): one instruction is scheduled differently: the target loads the
// floor root's simBody (`mov ecx, [edx + 0x2c]`) before storing the (0, -delta, 0) temporary, this compile after it
// (the same x87/load scheduling residual as RunningBase above). Accepted steps: early returns setting flag11 (draft:
// nested ifs -> 343 bytes, `test ah, 5; jp` and the flag11 block moved to the end), and holding getBranchForce().y as a
// const float& (draft: Vector3 reference -> `fsub [ecx + 4]` without `add ecx, 4`).
// Batch 36 rejected: `-G3D::Vector3(0, delta, 0)` for the floor force (identical); a scratch Body2008.h whose
// accumulateForce tests and calls `root->simBody` without the local (identical, simBody load still after the stores).
// RunningBase 00666550 batch 36: file-local inline maxMoveForce/minMoveForce with their static locals (not inlined,
// clamp argument pushes unchanged).
void Jumping::onComputeForce(float dt)
{
    Flying::onComputeForce(dt);
    if (flag11)
        return;
    Body* body = getHumanoid()->getRootBody();
    if (!body) {
        flag11 = true;
        return;
    }
    float jumpForce = (50.0f - body->getVelocity().linear.y) * 5000.0f;
    if (jumpForce <= 0.0f) {
        flag11 = true;
        return;
    }
    if (getFloorPrimitive()) {
        Body* floorRoot = getFloorPrimitive()->getBody()->getRoot();
        float lift = std::min(body->getBranchMass(), floorRoot->getBranchMass()) * jumpForce;
        const float& currentY = body->getBranchForce().y;
        if (lift > currentY) {
            float delta = lift - currentY;
            body->accumulateForceAtBranchCofm(G3D::Vector3(0.0f, delta, 0.0f));
            floorRoot->accumulateForce(G3D::Vector3(0.0f, -delta, 0.0f), floorTouchInWorld);
        }
    }
}
}
}
