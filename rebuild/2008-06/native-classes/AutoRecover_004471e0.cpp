// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: RBX::Reflection::EnumDesc<CRenderSettings::GraphicsMode>::EnumDesc(); donor ios-2013 RBX/EnumDesc_1.c 00009ab0 ('GraphicsMode').
#include "CRenderSettings.h"
#include "reflection/enumconverter.h"

namespace RBX {
namespace Reflection {
template <>
EnumDesc<CRenderSettings::GraphicsMode>::EnumDesc() : EnumDescriptor("GraphicsMode", typeid(CRenderSettings::GraphicsMode))
{
	addPair((CRenderSettings::GraphicsMode)1, "Automatic");
	addPair((CRenderSettings::GraphicsMode)2, "OpenGL stable");
	addPair((CRenderSettings::GraphicsMode)3, "Direct3D experimental");
	addPair((CRenderSettings::GraphicsMode)4, "OpenGL experimental");
	addPair((CRenderSettings::GraphicsMode)5, "No Graphics");
}
}
}
