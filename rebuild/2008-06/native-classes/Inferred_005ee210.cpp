// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// INFERRED: RBX::Reflection::EnumPropDescriptor::sub_005ee210 (placeholder name for 005ee210 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "reflection/reflection.h"
#include "v8datamodel/PartInstance.h"

namespace RBX {
namespace Reflection {

template<>
std::string EnumPropDescriptor<PartInstance, SurfaceType>::sub_005ee210(const DescribedBase* instance) const
{
	SurfaceType value = SurfaceType(0);
	value = this->getValue(instance);
	const EnumDesc<SurfaceType>& desc = EnumDesc<SurfaceType>::singleton();
	return desc.convertToString(value);
}

}
}
