// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// hand-written: 004aaa80 EnumPropDescriptor<CRenderSettings,GraphicsMode> ODR variant reading enumDescPtr (+0x20)
// roc-sym: ?sub_004aaa80@?$EnumPropDescriptor@VCRenderSettings@@W4GraphicsMode@1@@Reflection@RBX@@QBEIPBVDescribedBase@23@@Z
#include "reflection/reflection.h"
#include "CRenderSettings.h"
#include "reflection/enumconverter.h"

namespace RBX { namespace Reflection {

template<>
size_t EnumPropDescriptor<CRenderSettings, CRenderSettings::GraphicsMode>::sub_004aaa80(const DescribedBase* instance) const
{
	return static_cast<const EnumDesc<CRenderSettings::GraphicsMode>*>(enumDescPtr)->convertToIndex(getValue(instance));
}

}}
