// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/_scratch_q3
// 2008-06 native RunService::raiseHeartbeat(float) 00557150 (one-float form; scratch RunStateOwner.h declares it).
#include "util/RunStateOwner.h"
namespace RBX
{
	void RunService::raiseHeartbeat(float step)
	{
		drainTasks();
		Notifier<RunService, Heartbeat>::raise(Heartbeat(gameTime(), step));
		event_Heartbeat.fire(this, step);
	}
}
