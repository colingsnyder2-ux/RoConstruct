// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// hand-written: 0060c120 EnumPropDescriptor<NetworkSettings,PhysicsSendMethod> setStringValue(string) ODR variant reading enumDescPtr (+0x20)
// roc-sym: ?sub_0060c120@?$EnumPropDescriptor@VNetworkSettings@RBX@@W4PhysicsSendMethod@12@@Reflection@RBX@@QBE_NPAVDescribedBase@23@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "Network/NetworkSettings.h"
#include "reflection/enumconverter.h"

namespace RBX { namespace Reflection {

// INFERRED: inline EnumDesc::convertToValue(const char*, Enum&) shape (see HopperBinSelect.cpp convertEnumText): c_str first, then desc, then lookup.
template<class Enum>
static inline bool convertEnumText(const EnumDesc<Enum>& desc, const char* text, Enum& value)
{
	return desc.convertToValue(Name::lookup(text), value);
}

template<>
bool EnumPropDescriptor<NetworkSettings, NetworkSettings::PhysicsSendMethod>::sub_0060c120(DescribedBase* instance, const std::string& text) const
{
	NetworkSettings::PhysicsSendMethod val;
	if (convertEnumText(*static_cast<const EnumDesc<NetworkSettings::PhysicsSendMethod>*>(enumDescPtr), text.c_str(), val))
	{
		setValue(instance, val);
		return true;
	}
	return false;
}

}}
