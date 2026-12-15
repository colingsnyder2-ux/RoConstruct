// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// 0063fc20 ?isSticky@GrabTool@RBX@@UBEPAVMouseCommand@2@XZ: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "tool/BasicMouseTools.h"
RBX::MouseCommand * RBX::GrabTool::isSticky() const
{
    return new RBX::GrabTool(workspace);
}
