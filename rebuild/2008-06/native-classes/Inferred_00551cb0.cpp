// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// 00551cb0: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "RbxGraphics/TextureProxyBase2008.h"
#include "util/Name.h"

#pragma optimize("", off)
void RBX::TextureProxyBase::setFloatProperty(float value)
{
    floatProperty = value;
}
#pragma optimize("", on)
