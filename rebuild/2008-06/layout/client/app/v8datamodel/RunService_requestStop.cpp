// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// The Tail/dirty-owner stand-in is not used. Method name is an INFERRED placeholder
#include "util/RunStateOwner.h"

namespace RBX
{
	void RunService::requestStop()
	{
		stopRequested = true;
		stateChangedCondition.notify_all();
	}
}
