// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS
// Inactive recovery of the ownerless HumanoidState predicate at 00643a30.
#include "humanoid/HumanoidState.h"

namespace RBX {
namespace HUMAN {

bool HumanoidState::tipped() const
{
    if (getRatio() < 0.85f)
        return true;
    return false;
}

}
}
