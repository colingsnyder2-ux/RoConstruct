// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: RBX::Reflection::EnumDesc<DebugSettings::ErrorReporting>::EnumDesc(); donor ios-2013 RBX/EnumDesc_39.c 00492590.
#include "v8datamodel/DebugSettings.h"
#include "reflection/enumconverter.h"

namespace RBX {
namespace Reflection {
template <>
EnumDesc<DebugSettings::ErrorReporting>::EnumDesc() : EnumDescriptor("ErrorReporting", typeid(DebugSettings::ErrorReporting))
{
	addPair(DebugSettings::DontReport, "DontReport");
	addPair(DebugSettings::Prompt, "Prompt");
	addPair(DebugSettings::Report, "Report");
}
}
}
