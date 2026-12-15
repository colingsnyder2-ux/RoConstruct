// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// 00443210 ?lookup@Reflection@Metadata@RBX@@QBEPAVClass@213@ABVClassDescriptor@13@_N@Z: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "reflection/Metadata.h"
RBX::Reflection::Metadata::Class * RBX::Metadata::Reflection::lookup(RBX::Reflection::ClassDescriptor const & a, bool b) const
{
    if (classes)
        return classes->lookup(a, b);
    return 0;
}
