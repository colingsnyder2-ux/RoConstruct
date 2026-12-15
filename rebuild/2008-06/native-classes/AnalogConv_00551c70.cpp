// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// 00551c70 ?setIntProperty@TextureProxyBase@RBX@@UAEXH@Z: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "RbxGraphics/TextureProxyBase2008.h"
#pragma optimize("", off)
void RBX::TextureProxyBase::setIntProperty(int v)
{
    intProperty = v;
}
