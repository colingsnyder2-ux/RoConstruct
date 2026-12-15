// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// hand-written: 005d0e60 EnumPropDescriptor<CRenderSettings,GraphicsMode> setIndexValue ODR variant reading enumDescPtr (+0x20)
// roc-sym: ?sub_005d0e60@?$EnumPropDescriptor@VCRenderSettings@@W4GraphicsMode@1@@Reflection@RBX@@QBE_NPAVDescribedBase@23@I@Z
#include "reflection/reflection.h"
#include "CRenderSettings.h"
#include "reflection/enumconverter.h"

namespace RBX { namespace Reflection {

template<>
bool EnumPropDescriptor<CRenderSettings, CRenderSettings::GraphicsMode>::sub_005d0e60(DescribedBase* instance, unsigned index) const
{
	CRenderSettings::GraphicsMode val;
	if (static_cast<const EnumDesc<CRenderSettings::GraphicsMode>*>(enumDescPtr)->convertToValue(index, val))
	{
		setValue(instance, val);
		return true;
	}
	return false;
}

}}
