// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// 00615820 ?capture@MouseCommand@RBX@@MAEXXZ: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "v8datamodel/MouseCommand.h"
void RBX::MouseCommand::capture()
{
    capturedMouse = (char)1;
}
