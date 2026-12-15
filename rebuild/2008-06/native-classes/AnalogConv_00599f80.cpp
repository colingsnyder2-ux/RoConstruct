// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// 00599f80 ?fromPrimitive@PartInstance@RBX@@SAPAV12@PAVPrimitive@2@@Z: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "v8datamodel/PartInstance.h"
RBX::PartInstance * RBX::PartInstance::fromPrimitive(RBX::Primitive * p)
{
    if (p != 0) {
        char* q = *(char**)((char*)p + 0xa4);
        if (q != 0)
            return (PartInstance*)(q - 0x1c0);
    }
    return 0;
}
