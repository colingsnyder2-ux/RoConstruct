// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
#include "reflection/property.h"
#include "reflection/enumconverter.h"

namespace RBX
{
namespace Reflection
{
void EnumPropertyDescriptor::sub_004485b0(const DescribedBase* instance, Value& value) const
{
	value = getEnumValue(instance);
}

}
}
