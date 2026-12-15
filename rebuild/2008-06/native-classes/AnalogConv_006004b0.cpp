// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// 006004b0 ?activate@Tool@RBX@@QAEXXZ: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "v8datamodel/Tool.h"
void RBX::Tool::activate()
{
    setFrontendActivationState(frontendActivationState + frontendActivationState % 2 + 1);
}
