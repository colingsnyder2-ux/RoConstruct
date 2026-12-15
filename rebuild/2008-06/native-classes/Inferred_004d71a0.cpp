// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// INFERRED: sub_004d71a0 (placeholder name for 004d71a0 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "util/Name.h"

namespace RBX {
extern bool showFrameRate;
extern bool showProfile;
namespace ViewNew {
void sub_004d71a0(bool b)
{
    showFrameRate = b;
    showProfile = b;
}
}
}
