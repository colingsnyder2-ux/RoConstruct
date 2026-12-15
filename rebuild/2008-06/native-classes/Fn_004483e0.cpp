// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// hand-written: 004483e0 EnumPropDescriptor<CRenderSettings,GraphicsMode> ODR variant reading enumDescPtr (+0x20)
// roc-sym: ?sub_004483e0@?$EnumPropDescriptor@VCRenderSettings@@W4GraphicsMode@1@@Reflection@RBX@@QBE?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PBVDescribedBase@23@@Z
#include "reflection/reflection.h"
#include "CRenderSettings.h"
#include "reflection/enumconverter.h"

namespace RBX { namespace Reflection {

template<>
std::string EnumPropDescriptor<CRenderSettings, CRenderSettings::GraphicsMode>::sub_004483e0(const DescribedBase* instance) const
{
	CRenderSettings::GraphicsMode value = CRenderSettings::GraphicsMode(0);
	value = this->getValue(instance);
	return static_cast<const EnumDesc<CRenderSettings::GraphicsMode>*>(enumDescPtr)->convertToString(value);
}

}}
