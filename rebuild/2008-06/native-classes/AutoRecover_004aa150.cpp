// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: RBX::Reflection::EnumDesc<NetworkSettings::PhysicsSendMethod>::EnumDesc(); donor ios-2013 RBX/EnumDesc_154.c 00a269d4.
#include "Network/NetworkSettings.h"
#include "reflection/enumconverter.h"

namespace RBX {
namespace Reflection {
template <>
EnumDesc<NetworkSettings::PhysicsSendMethod>::EnumDesc() : EnumDescriptor("PhysicsSendMethod", typeid(NetworkSettings::PhysicsSendMethod))
{
	addPair(NetworkSettings::ErrorComputation, "ErrorComputation");
	addPair(NetworkSettings::RoundRobin, "RoundRobin");
}
}
}
