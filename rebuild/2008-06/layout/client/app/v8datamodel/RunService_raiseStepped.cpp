// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/RunStateOwner.h"

namespace RBX
{
	void RunService::raiseStepped(float step)
	{
		float time = static_cast<float>(unknown0x1b8 += step);
		Notifier<RunService, Stepped>::raise(Stepped(time, step));
		event_Stepped.fire(this, time, step);
	}
}
