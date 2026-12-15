// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// INFERRED: sub_00643280 (placeholder name for 00643280 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "humanoid/HumanoidStates1.h"
#include "AppUnit664/HumanoidForceLimits.h"
#include "util/Name.h"

namespace RBX {

HUMAN::Landed* sub_00643280(Humanoid* humanoid)
{
    return new HUMAN::Landed(humanoid);
}

}
