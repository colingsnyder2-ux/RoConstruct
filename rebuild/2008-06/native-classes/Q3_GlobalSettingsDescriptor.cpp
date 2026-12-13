// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/_scratch_q3
// 2008-06 native Reflection::Described<GlobalSettings, sGlobalSettings, NonFactoryProduct<ServiceProvider, sGlobalSettings>>::classDescriptor() 0049ec10.
#include "v8datamodel/GlobalSettings.h"
namespace RBX
{
	namespace Reflection
	{
		template class Described<GlobalSettings, sGlobalSettings, NonFactoryProduct<ServiceProvider, sGlobalSettings> >;
	}
}
