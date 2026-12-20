// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/floorvel /I{headers}/variants/part-embedded /I{headers}/engine-world
// Inactive native HumanoidState::getFloorVelocity 00643a70 (2008-06). Not in any build list.
#define NATIVE_HUMANOID2008_DONOR_CONNECTOR
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8datamodel/PartInstance.h"
#include "humanoid/HumanoidState.h"
#include "humanoid/Humanoid2008.h"
#include "v8world/World.h"
#include "util/Velocity.h"

namespace RBX {
namespace HUMAN {

// 00643a70: floorPart (+0x24) ? floor Primitive body PV at floorTouchInWorld (+0x2c), all six floats scaled by
// world->throttlePercentage (+0x80) : static Velocity::zero() (0097d568).
Velocity HumanoidState::getFloorVelocity(float dt)
{
    PartInstance* part = floorPart.get();
    Primitive* prim = part ? part->getPrimitive() : NULL;
    if (prim) {
        World* world = humanoid->getWorld();
        Velocity v = prim->getBody()->getPV().velocityAtPoint(floorTouchInWorld);
        float t = world->throttlePercentage;
        v.linear *= t; v.rotational *= t; return v;
    }
    return Velocity::zero();
}

}
}
