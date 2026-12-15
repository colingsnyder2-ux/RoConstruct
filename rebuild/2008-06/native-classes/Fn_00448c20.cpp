// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// hand-written: 00448c20 EnumPropDescriptor<CRenderSettings,GraphicsMode> ODR variant reading enumDescPtr (+0x20); body from Inferred_00448c20.cpp
// roc-sym: ?sub_00448c20@?$EnumPropDescriptor@VCRenderSettings@@W4GraphicsMode@1@@Reflection@RBX@@QBE_NPAVDescribedBase@23@H@Z
#include "reflection/reflection.h"
#include "CRenderSettings.h"
#include "reflection/enumconverter.h"

namespace RBX { namespace Reflection {

template<>
bool EnumPropDescriptor<CRenderSettings, CRenderSettings::GraphicsMode>::sub_00448c20(DescribedBase* instance, int intValue) const
{
	if (enumDescPtr->isValue(intValue))
	{
		setValue(instance, static_cast<CRenderSettings::GraphicsMode>(intValue));
		return true;
	}
	return false;
}

}}
