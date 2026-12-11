// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/scriptevent-double
// 2008-06 native RBX::ScriptContext::setTimeout 005ae8f0 (inactive): reflected function "SetTimeout"(seconds). Starts the
// "ScriptContext Timeout" watchdog thread (005ab4b0, AppUnit5A8_2008ScriptContext.cpp) on first use, else wakes it.
#include "script/ScriptContext.h"
#include "script/Script.h"
#include "security/SecurityContext.h"
#include "G3D/System.h"
#include "lua.h"
#include "lualib.h"
#include "boost/bind.hpp"

namespace RBX
{
	// INFERRED: native wrapper has priority parameter absent from donor header (see AppUnit54C_2008RunService.cpp).
	boost::function0<void> background_function(const boost::function0<void>& threadfunc, const char* name, int priority);

	void ScriptContext::setTimeout(double seconds)
	{
		boost::mutex::scoped_lock lock(exeMutex);

		exeTime0 = seconds;
		exeTime1 = (exeTime0 != 0) ? G3D::System::getLocalTime() + exeTime0 : 0.0;

		if (exeTime0 != 0)
		{
			if (!exeThread)
			{
				exeThread.reset(new boost::thread(background_function(boost::bind(&ScriptContext::watchdog, shared_from(this)), "ScriptContext Timeout", 0)));

				if (globalState)
					lua_sethook(globalState, ScriptContext::scriptHook, LUA_MASKCOUNT, 1000);
			}
			else
			{
				exeCondition.notify_one();
			}
		}
	}
}
