// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
#include "reflection/reflection.h"
#include "CRenderSettings.h"
#include "reflection/enumconverter.h"

namespace RBX
{
namespace Reflection
{
template<class Class, typename Enum>
bool EnumPropDescriptor<Class, Enum>::sub_00448c20(DescribedBase* instance, int intValue) const
{
	if (enumDescPtr->isValue(intValue))
	{
		setValue(instance, static_cast<Enum>(intValue));
		return true;
	}
	return false;
}

template bool EnumPropDescriptor<CRenderSettings, CRenderSettings::GraphicsMode>::sub_00448c20(DescribedBase* instance, int intValue) const;

}
}
