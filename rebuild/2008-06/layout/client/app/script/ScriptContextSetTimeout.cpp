// =============================================================================
// ScriptContextSetTimeout.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/script/ScriptContextSetTimeout.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "script/ScriptContext.h"
#include "script/Script.h"
#include "security/SecurityContext.h"
#include "G3D/System.h"
#include "lua.h"
#include "lualib.h"
#include "boost/bind.hpp"

namespace RBX
{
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
