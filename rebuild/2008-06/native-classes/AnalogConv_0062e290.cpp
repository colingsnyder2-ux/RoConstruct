// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// 0062e290 ?abort@Rocket@RBX@@QAEXXZ: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "v8datamodel/Rocket.h"
void RBX::Rocket::abort()
{
    active = (char)0;
}
