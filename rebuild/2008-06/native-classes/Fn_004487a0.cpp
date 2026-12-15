// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers}/std-noinline-string
// hand-written: 004487a0 EnumPropDescriptor<CRenderSettings,GraphicsMode> ODR variant reading enumDescPtr (+0x20)
// roc-sym: ?sub_004487a0@?$EnumPropDescriptor@VCRenderSettings@@W4GraphicsMode@1@@Reflection@RBX@@QBE_NPAVDescribedBase@23@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z
#include "reflection/reflection.h"
#include "CRenderSettings.h"
#include "reflection/enumconverter.h"

namespace RBX { namespace Reflection {

template<>
bool EnumPropDescriptor<CRenderSettings, CRenderSettings::GraphicsMode>::sub_004487a0(DescribedBase* instance, const std::string& text) const
{
	CRenderSettings::GraphicsMode val;
	if (static_cast<const EnumDesc<CRenderSettings::GraphicsMode>*>(enumDescPtr)->convertToValue(text.c_str(), val))
	{
		setValue(instance, val);
		return true;
	}
	return false;
}

}}
