// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/_scratch_ss
// 2008-06 RunService::raiseStepped(float) 005571b0 (113 B). Same body as the guarded block in AppUnit54C_2008RunService.cpp;
// scratch RunStateOwner.h declares the one-float overload (core header says raiseStepped(float, float)).
#include "util/RunStateOwner.h"
#include "util/StandardOut.h"
#include <exception>
#include "v8datamodel/DataModel.h"

namespace RBX
{
	void RunService::raiseStepped(float step)
	{
		float time = static_cast<float>(unknown0x1b8 += step);
		Notifier<RunService, Stepped>::raise(Stepped(time, step));
		event_Stepped.fire(this, time, step);
	}
}
