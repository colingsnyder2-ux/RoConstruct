// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: RBX::Reflection::EnumDesc<NetworkSettings::PhysicsReceiveMethod>::EnumDesc(); donor ios-2013 RBX/EnumDesc_156.c 00a26c24.
#include "Network/NetworkSettings.h"
#include "reflection/enumconverter.h"

namespace RBX {
namespace Reflection {
template <>
EnumDesc<NetworkSettings::PhysicsReceiveMethod>::EnumDesc() : EnumDescriptor("PhysicsReceiveMethod", typeid(NetworkSettings::PhysicsReceiveMethod))
{
	addPair(NetworkSettings::Direct, "Direct");
	addPair(NetworkSettings::Interpolation, "Interpolation");
}
}
}
