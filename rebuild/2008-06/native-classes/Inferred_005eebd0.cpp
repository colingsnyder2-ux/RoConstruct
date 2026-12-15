// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// INFERRED: RBX::Reflection::EnumPropDescriptor::sub_005eebd0 (placeholder name for 005eebd0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "reflection/reflection.h"
#include "CRenderSettings.h"
#include "v8datamodel/GameSettings.h"

namespace RBX {
namespace Reflection {

template<>
std::string EnumPropDescriptor<GameSettings, CRenderSettings::AASamples>::sub_005eebd0(const DescribedBase* instance) const
{
	CRenderSettings::AASamples value = CRenderSettings::AASamples(0);
	value = this->getValue(instance);
	const EnumDesc<CRenderSettings::AASamples>& desc = EnumDesc<CRenderSettings::AASamples>::singleton();
	return desc.convertToString(value);
}

}
}
