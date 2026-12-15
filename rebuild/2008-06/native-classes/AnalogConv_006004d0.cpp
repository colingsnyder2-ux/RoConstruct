// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// 006004d0 ?deactivate@Tool@RBX@@QAEXXZ: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "v8datamodel/Tool.h"
void RBX::Tool::deactivate()
{
    return setFrontendActivationState(frontendActivationState + (frontendActivationState + 1) % 2 + 1);
}
