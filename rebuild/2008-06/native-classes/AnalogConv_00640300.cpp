// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// 00640300 ?isSticky@GameTool@RBX@@UBEPAVMouseCommand@2@XZ: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "tool/BasicMouseTools.h"
RBX::MouseCommand * RBX::GameTool::isSticky() const
{
    return new RBX::GameTool(workspace);
}
