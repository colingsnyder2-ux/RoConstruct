// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast
#include "humanoid/HumanoidState.h"

namespace RBX {
namespace HUMAN {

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
