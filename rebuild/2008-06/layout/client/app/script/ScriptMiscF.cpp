// =============================================================================
// ScriptContext__ScriptContext2008State.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/script/ScriptContext__ScriptContext2008State.cpp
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

#include "script/Script.h"
#include "script/ScriptContext.h"
#include "script/ThreadRef.h"
#include "util/StandardOut.h"
#include "v8datamodel/DebugSettings.h"
#include "lobject.h"
#include "LuaBridge2008/LuaArguments2008.h"
#include "v8datamodel/Stats.h"
#include "boost/bind.hpp"
#include "script/LuaMemory.h"
#include <algorithm>
#include "AppUnit4BC_2008/AssociationTimeStamp.h"
#include "lua/lua.hpp"
#include "lauxlib.h"

using namespace RBX;

namespace RBX
{
	// INFERRED: the per-type item index of Association<Associated>. openrbx util/Association.h has a private member
	template<typename Associated, typename U>
	struct AssociationItemIndex
	{
		static const size_t& get(size_t& counter)
		{
			static const size_t index = counter++;
			return index;
		}
	};

	template<typename Associated>
	template<typename U>
	bool Association<Associated>::contains() const
	{
		return items.size() > AssociationItemIndex<Associated, U>::get(count()) && items[AssociationItemIndex<Associated, U>::get(count())] != NULL;
	}

	template<typename Associated>
	template<typename U>
	void Association<Associated>::remove()
	{
		if (items.size() > AssociationItemIndex<Associated, U>::get(count()))
		{
			delete items[AssociationItemIndex<Associated, U>::get(count())];
			items[AssociationItemIndex<Associated, U>::get(count())] = NULL;
		}
	}
}

void ScriptContext::disassociateState(Script* script)
{
	Association<Instance>& assoc = script->assoc;

	if (assoc.contains<Lua::ThreadRef::NodePtr>())
	{
		assoc.get<Lua::ThreadRef::NodePtr>()->eraseAllRefs();
		assoc.remove<Lua::ThreadRef::NodePtr>();
	}
}

// INFERRED: the file-static context counter of the original ScriptContext unit (dword 00976b74; decremented by
static int contextCount = 0;

void ScriptContext::closeState()
{
	if (globalState)
	{
		commandLineSandbox.reset();

		try
		{
			Lua::ThreadRef::Node::get(globalState)->eraseAllRefs();

			std::set<Script*> copy = scripts;
			std::for_each(copy.begin(), copy.end(), boost::bind(&ScriptContext::disassociateState, this, _1));

			yieldEvent.reset(NULL);
		}
		catch (std::exception& e)
		{
			StandardOut::singleton()->print(MESSAGE_ERROR, "Exception thrown while cleaning up Lua: %s", e.what());
		}

		lua_close(globalState);
		contextCount--;

		{
			size_t heapSize, heapCount, maxHeapSize, maxHeapCount;
			allocator->getHeapStats(heapSize, heapCount, maxHeapSize, maxHeapCount);
			allocator->clearHeapMax();

			if (contextCount == 0 && (heapSize > 0 || heapCount > 0))
				StandardOut::singleton()->print(MESSAGE_ERROR, "Script memory leaks: %d bytes, %d blocks", heapSize, heapCount);
		}

		globalState = NULL;
	}
}

void ScriptContext::removeScript(Script* script)
{
	if (scripts.erase(script))
	{
		disassociateState(script);

		std::vector<boost::shared_ptr<Script> >::iterator it = std::find(pendingScripts.begin(), pendingScripts.end(), shared_from(script));
		if (it != pendingScripts.end())
			pendingScripts.erase(it);
	}
}

void ScriptContext::reportError(lua_State* thread)
{
	lua_Debug ar;

	StandardOut::singleton()->print(MESSAGE_ERROR, "%s", lua_tostring(thread, -1));

	if (DebugSettings::singleton().stackTracingEnabled)
	{
		if (lua_getstack(thread, 0, &ar))
		{
			bool hasStack = false;
			int level = 0;
			do
			{
				if (!lua_getstack(thread, level++, &ar))
					break;

				if (lua_getinfo(thread, "nSlu", &ar) && ar.currentline >= 0)
				{
					hasStack = true;
					char source[0x40];
					luaO_chunkid(source, ar.source, 0x40);
					if (ar.name)
						StandardOut::singleton()->print(MESSAGE_INFO, "%s, line %d - %s %s", source, ar.currentline, ar.namewhat, ar.name);
					else
						StandardOut::singleton()->print(MESSAGE_INFO, "%s, line %d", source, ar.currentline);
				}
			} while (level < 12);

			if (hasStack && level < 12)
				StandardOut::singleton()->print(MESSAGE_INFO, "   stack end");
		}
	}
	else
	{
		StandardOut::singleton()->print(MESSAGE_ERROR, "%s", lua_tostring(thread, -1));
	}
}

void ScriptContext::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
{
	Notifier<RunService, RunTransition>::disconnect(runService, this);
	Notifier<RunService, Heartbeat>::disconnect(runService, this);

	if (oldProvider && !newProvider)
		closeState();

	if (statsItem)
	{
		statsItem->setParent(NULL);
		statsItem.reset();
	}

	RunService* newRunService;

	if (newProvider)
	{
		Stats::StatsService* statsService = newProvider->create<Stats::StatsService>();
		if (statsService)
		{
			statsItem = Creatable<Instance>::create<Stats::Item>("Lua");
			statsItem->setParent(statsService);
			statsItem->createBoundChildItem("disabled", scriptsDisabled);
			statsItem->createChildItem<int>("threads", boost::bind(&ScriptContext::getThreadCount, this));
		}

		newRunService = newProvider->create<RunService>();
	}
	else
	{
		newRunService = NULL;
	}

	runService = shared_from(newRunService);
	Notifier<RunService, RunTransition>::connect(runService, this);
	Notifier<RunService, Heartbeat>::connect(runService, this);
}

static size_t pushArguments(const Reflection::ValueCollection& arguments, lua_State* thread)
{
	size_t result = 0;
	for (Reflection::ValueCollection::const_iterator it = arguments.begin(), end = arguments.end(); it != end; ++it)
		result += Lua::LuaArguments2008::push(*it, thread);

	return result;
}

namespace RBX
{
	void sub_005ad6d0(std::auto_ptr<std::vector<Reflection::Value> >& values, lua_State* L, unsigned int count);
}

std::auto_ptr<Reflection::ValueCollection> ScriptContext::executeInNewThread(Security::Identities identity, const char* script, const char* name, const Reflection::ValueCollection& arguments)
{
	std::auto_ptr<Reflection::ValueCollection> result;
	executeInNewThread(
		identity,
		script,
		name,
		boost::bind(&pushArguments, boost::cref(arguments), _1),
		boost::bind(&sub_005ad6d0, boost::ref(result), _1, _2)
	);
	return result;
}

// INFERRED: 005b03b0 binds two trivial free functions, identical-code folded in the client: readResults 0047d410
static size_t pushNoArguments(lua_State*)
{
	return 0;
}

static void readNoResults(lua_State*, size_t)
{
}

void ScriptContext::executeInNewThread(Security::Identities identity, const char* script, const char* name)
{
	executeInNewThread(identity, script, name, boost::bind(&pushNoArguments, _1), boost::bind(&readNoResults, _1, _2));
}

void ScriptContext::resume(lua_State* thread, PushArgumentsClosure pushArguments, ReadResultsClosure readResults)
{
	int top = lua_gettop(thread);

	int narg = pushArguments(thread);

	if (resume(thread, narg) != Error)
	{
		const int returnCount = lua_gettop(thread) - top + 1;

		try
		{
			readResults(thread, returnCount);
		}
		catch (...)
		{
			lua_pop(thread, returnCount);
			throw;
		}

		lua_pop(thread, returnCount);
	}
	else
	{
		std::string err = Lua::LuaArguments(thread, -1);
		lua_settop(thread, 0);
		throw std::runtime_error(err);
	}
}

void ScriptContext::executeInNewThread(Security::Identities identity, const char* script, const char* name, PushArgumentsClosure pushArguments, ReadResultsClosure readResults)
{
	openState();

	lua_State* L;
	lua_State* newThread;

	if (identity == Security::CmdLine)
	{
		if (commandLineSandbox.empty())
		{
			{
				Lua::ThreadRef threadRef(lua_newthread(globalState));
				commandLineSandbox = threadRef;
			}

			if (commandLineSandbox.empty())
				throw std::runtime_error("Unable to create trusted sandbox thread");

			sandboxThread(commandLineSandbox.thread());
			setThreadIdentity(commandLineSandbox.thread(), Security::CmdLine);
			lua_pop(globalState, 1);
		}

		L = commandLineSandbox.thread();
		newThread = lua_newthread(L);
	}
	else
	{
		L = globalState;
		newThread = lua_newthread(L);
		sandboxThread(newThread);
		setThreadIdentity(newThread, identity);
	}

	if (!newThread)
	{
		StandardOut::singleton()->print(MESSAGE_ERROR, "ScriptContext::execute: Unable to create a new thread");
		throw std::runtime_error("Unable to create a new thread");
	}

	Lua::ScopedPopper popper(L, 1);

	std::string sName("=");

	if (name)
		sName += name;
	else
		sName += "Script";

	if (luaL_loadbuffer(newThread, script, strlen(script), sName.c_str()))
	{
		std::string err = Lua::LuaArguments(newThread, -1);
		lua_pop(newThread, 1);

		StandardOut::singleton()->print(MESSAGE_ERROR, err.c_str());
		throw std::runtime_error(err);
	}

	resume(newThread, pushArguments, readResults);
}
