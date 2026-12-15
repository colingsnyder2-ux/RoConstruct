// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 TextureProxyBase::setFloatProperty 00551cb0 (22 B): the original is an unoptimized (/Od) copy of the in-class
// body (ebp frame, this spilled to [ebp-4]) emitted next to setIntProperty 00551c70 (AnalogConv_00551c70.cpp).
#include "RbxGraphics/TextureProxyBase2008.h"
#pragma optimize("", off)
void RBX::TextureProxyBase::setFloatProperty(float value)
{
    floatProperty = value;
}
