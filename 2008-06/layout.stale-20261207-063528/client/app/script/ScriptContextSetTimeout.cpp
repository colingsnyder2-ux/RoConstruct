// =============================================================================
// ScriptContextSetTimeout.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/script/ScriptContextSetTimeout.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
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

// 00976b98 (static initializer 007f4f80: "SetTimeout", "seconds", ctor 005ad9f0, AnyCaller). INFERRED: object name.
static RBX::Reflection::BoundFuncDesc<RBX::ScriptContext, void(double), 1> f_setTimeout(&RBX::ScriptContext::setTimeout, "SetTimeout", "seconds", RBX::Reflection::FunctionDescriptor::AnyCaller);
