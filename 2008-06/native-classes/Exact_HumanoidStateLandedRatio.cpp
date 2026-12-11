// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast
#include "humanoid/HumanoidState.h"

namespace RBX {
namespace HUMAN {

__declspec(noinline) float HumanoidState::getRatio() const
{
    // INFERRED: placeholder helper for 006439b0; kept non-constant to force a call.
    volatile float value = 0.0f;
    return value;
}

bool HumanoidState::tipped() const
{
    if (getRatio() < 0.85f)
        return true;
    return false;
}

bool HumanoidState::upright() const
{
    if (getRatio() > 0.9f)
        return true;
    return false;
}

}
}
