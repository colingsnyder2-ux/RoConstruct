// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/_scratch_q5
// 2008-06 native RunService::raiseStepped(float) 005571b0 (one-float form; scratch RunStateOwner.h declares it) and
// the Notifier<RunService,Stepped>::raise 005549e0 it calls. gameTime accumulates in double +0x1b8.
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
