// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "util/MovementKeys.h"

namespace RBX
{
bool MovementKeys::sub_005a0160() const
{
    return w || s || a || d;
}

}
