// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "v8tree/Service.h"

namespace RBX
{
	void ServiceProvider::onDescendentAdded(Instance* instance)
	{
		Instance::onDescendentAdded(instance);
		instance->onServiceProvider(NULL, this);
	}
}
