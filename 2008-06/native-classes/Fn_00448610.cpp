// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// hand-written: 00448610 EnumPropDescriptor<CRenderSettings,GraphicsMode> ODR variant reading enumDescPtr (+0x20)
// roc-sym: ?sub_00448610@?$EnumPropDescriptor@VCRenderSettings@@W4GraphicsMode@1@@Reflection@RBX@@QBE_NPAVDescribedBase@23@ABVName@3@@Z
#include "reflection/reflection.h"
#include "CRenderSettings.h"
#include "reflection/enumconverter.h"

namespace RBX { namespace Reflection {

template<>
bool EnumPropDescriptor<CRenderSettings, CRenderSettings::GraphicsMode>::sub_00448610(DescribedBase* instance, const Name& name) const
{
	CRenderSettings::GraphicsMode val;
	if (static_cast<const EnumDesc<CRenderSettings::GraphicsMode>*>(enumDescPtr)->convertToValue(name, val))
	{
		setValue(instance, val);
		return true;
	}
	return false;
}

}}
