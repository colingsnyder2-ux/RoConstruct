// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// 00640700 ?isSticky@AxisMoveTool@RBX@@UBEPAVMouseCommand@2@XZ: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "tool/AxisMoveTool.h"
RBX::MouseCommand * RBX::AxisMoveTool::isSticky() const
{
    return new RBX::AxisMoveTool(workspace);
}
