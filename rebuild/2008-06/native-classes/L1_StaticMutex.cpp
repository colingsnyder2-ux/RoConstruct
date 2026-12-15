// L1 queue batch (inactive): 0056be10 returns a function-local static GuidRegistryMutex (ctor 563070, atexit dtor).
// INFERRED: the accessor name and that it is the registry mutex (ctor 00563070 doubles as boost::recursive_mutex).
#include "util/GuidRegistry.h"
namespace RBX
{
	GuidRegistryMutex& L1_staticMutex_0056be10()
	{
		static GuidRegistryMutex m;
		return m;
	}
}
