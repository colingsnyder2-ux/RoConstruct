// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// INFERRED: RBX::Reflection::EnumPropDescriptor::sub_005ed830 (placeholder name for 005ed830 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "reflection/reflection.h"
#include "v8datamodel/PartInstance.h"

namespace RBX {
namespace Reflection {

template<>
bool EnumPropDescriptor<PartInstance, SurfaceType>::sub_005ed830(DescribedBase* instance, int intValue) const
{
	const EnumDesc<SurfaceType>& desc = EnumDesc<SurfaceType>::singleton();
	if (desc.isValue(intValue)) {
		this->setValue(instance, SurfaceType(intValue));
		return true;
	}
	return false;
}

}
}
