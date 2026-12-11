// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/part-embedded
#undef _RELEASEASSERT
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Surface.h"

namespace RBX {

// 005f12a0 / 005f1300 / 005f1360: the inlined Primitive::getSurfaceData(surfId) (static default SurfaceData at 0097abc4)
// read at inputType / paramA / paramB. Local const Primitive& + NormalId copy reproduce the register order (surfId in ecx).
Controller::InputType Surface::getInput() const
{
    const Primitive& prim = partInstance->primitive;
    NormalId id = surfId;
    const SurfaceData& d = prim.getSurfaceData(id);
    return d.inputType;
}

float Surface::getParamA() const
{
    const Primitive& prim = partInstance->primitive;
    NormalId id = surfId;
    const SurfaceData& d = prim.getSurfaceData(id);
    return d.paramA;
}

float Surface::getParamB() const
{
    const Primitive& prim = partInstance->primitive;
    NormalId id = surfId;
    const SurfaceData& d = prim.getSurfaceData(id);
    return d.paramB;
}

}
