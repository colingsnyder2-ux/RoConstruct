// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// INFERRED: RBX::Reflection::EnumPropDescriptor::sub_005ee860 (placeholder name for 005ee860 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "reflection/reflection.h"
#include "reflection/EnumConverter.h"
#include "v8datamodel/PartInstance.h"

namespace RBX {
namespace Reflection {

template<>
bool EnumPropDescriptor<PartInstance, SurfaceType>::sub_005ee860(DescribedBase* instance, const Name& name) const
{
	SurfaceType value;
	if (EnumDesc<SurfaceType>::singleton().convertToValue(name, value))
	{
		getset->setValue(instance, value);
		return true;
	}
	return false;
}

}
}
