// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// GlobalSettingsItem<DebugSettings>::sing 0096c318: the static singleton pointer (zero-initialised .bss), tested by the
// singleton() instance 00407be0 in AppUnit404Templates.cpp. Same definition shape as AuthoringSettings.cpp.
#include "v8datamodel/DebugSettings.h"
#include "v8tree/Instance.h"
#include "util/Object.h"

namespace RBX
{
	template<>
	GlobalSettingsItem<DebugSettings, sDebugSettings>* GlobalSettingsItem<DebugSettings, sDebugSettings>::sing = NULL;
}
