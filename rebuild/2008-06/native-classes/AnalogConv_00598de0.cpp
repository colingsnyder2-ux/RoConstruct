// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// 00598de0 ?getSurfaces@PartInstance@RBX@@QAEAAVSurfaces@2@XZ: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "v8datamodel/PartInstance.h"
RBX::Surfaces & RBX::PartInstance::getSurfaces()
{
    return surfaces;
}
