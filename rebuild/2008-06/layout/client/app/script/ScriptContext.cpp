// ScriptContext.cpp
// Runs Lua scripts: VM setup, globals, threads, timeouts, property bridging and script lifetime.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "lua/lua.hpp"
#include "lualib.h"
#include "LuaBridge2008/LuaSignalBridge2008.h"
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "util/Sound.h"
#include "reflection/Metadata.h"
#include "v8datamodel/DebugSettings.h"
#include "lobject.h"
#include "LuaBridge2008/LuaArguments2008.h"
#include "AppUnit4BC_2008/AssociationTimeStamp.h"
#include "v8datamodel/Workspace.h"
#include "Network/API.h"
#include "v8tree/ServiceFind.h"

namespace RBX
{
	char sScriptContext[] = "ScriptContext";

	XmlElement* ScriptContext::write()
	{
		return NULL;
	}

	namespace Lua
	{
		// Returns the Lua string at an index or throws "String expected".
		const char* safe_lua_tostring(lua_State* thread, int index)
		{
			const char* value = lua_tolstring(thread, index, 0);
			if (!value)
			{
				std::string message("String expected");
				throw std::runtime_error(message);
			}
			return value;
		}
	}

	// Fetches the owning ScriptContext stored in the Lua state's globals.
	inline ScriptContext& ScriptContext::getContext(lua_State* thread)
	{
		lua_pushlightuserdata(thread, RBX_LUA_GLOBAL_SCRIPTCONTEXT);
		lua_gettable(thread, LUA_GLOBALSINDEX);
		ScriptContext* context = static_cast<ScriptContext*>(lua_touserdata(thread, -1));
		lua_pop(thread, 1);
		return *context;
	}

	int ScriptContext::time(lua_State* L)
	{
		lua_pushnumber(L, getContext(L).runService->gameTime());
		return 1;
	}

	// Lua printidentity(): prints the current security identity, with an optional prefix.
	int ScriptContext::printidentity(lua_State* L)
	{
		if (lua_isstring(L, -1))
			StandardOut::singleton()->print(
			    MESSAGE_OUTPUT, "%s %d", lua_tostring(L, -1), Security::Context::current().identity);
		else
			StandardOut::singleton()->print(
			    MESSAGE_OUTPUT, "Current identity is %d", Security::Context::current().identity);
		return 0;
	}

	// Lua dofile(): administrator only; loads a content file and runs it.
	int ScriptContext::dofile(lua_State* thread)
	{
		Security::Context::current().requirePermission(Security::Administrator, "dofile");
		const char* path = luaL_optstring(thread, 1, 0);
		int top = lua_gettop(thread);
		ContentId id(path);
		const std::string& file = ServiceProvider::create<ContentProvider>(&getContext(thread))->getFile(id);
		if (luaL_loadfile(thread, file.c_str()) != 0)
			lua_error(thread);
		lua_call(thread, 0, LUA_MULTRET);
		return lua_gettop(thread) - top;
	}

	// Resumes a Lua thread under its identity, refusing game scripts once execution has timed out.
	ScriptContext::Result ScriptContext::resume(lua_State* thread, int narg)
	{
		int n;
		{
			ScriptImpersonator impersonate(thread);
			if (exeState)
			{
				if (Security::Context::current().identity == Security::GameScript)
					throw std::runtime_error("Game script timout");
			}
			n = lua_resume(thread, narg);
		}

		switch (n)
		{
			case 0:
				return Success;

			case 1:
				if (!RobloxExtraSpace::get(thread)->yieldCaptured)
					yieldEvent->queueWaiter(thread);

				return Yield;

			default:
				reportError(thread);
				return Error;
		}
	}
}

// Returns the Lua thread count kept just before the global state, or zero if not open.
unsigned int RBX::ScriptContext::getThreadCount() const
{
	void* p = globalState;
	if (p != 0)
	{
		return **(int**)((char*)p - 0xc);
	}
	return 0;
}

namespace RBX
{
	// Calls a Lua function reference with pushed arguments and collects its results.
	void ScriptContext::call(const Lua::FunctionRef& f,
	    boost::function1<unsigned int, lua_State*, std::allocator<boost::function_base> > pushArguments,
	    boost::function2<void, lua_State*, unsigned int, std::allocator<boost::function_base> > readResults)
	{
		if (f.empty())
			throw std::runtime_error("Cannot call a nil function");
		Lua::lua_pushfunction(f.thread(), f);
		resume(f.thread(), pushArguments, readResults);
	}
}

using namespace RBX;

// Records a script and starts it unless it is disabled.
void ScriptContext::addScript(Script* script)
{
	if (scripts.insert(script).second == true)
	{
		if (!script->isDisabled())
			startScript(shared_from(script));
	}
}

// Starts a script's code in a new thread, or queues it while code or scripting is unavailable.
void ScriptContext::startScript(boost::shared_ptr<Script> script)
{
	if (scriptsDisabled)
	{
		pendingScripts.push_back(script);
		return;
	}

	boost::shared_ptr<const std::string> code = script->requestCode();

	if (!code)
	{
		pendingScripts.push_back(script);
		return;
	}

	openState();
	lua_State* thread = lua_newthread(globalState);

	if (!thread)
	{
		throw std::runtime_error(G3D::format("Unable to create a new thread for %s", script->getName().c_str()));
	}

	Lua::ScopedPopper popper(globalState, 1);

	// INFERRED: inline copy of ScriptContext::sandboxThread
	lua_newtable(thread);
	lua_newtable(thread);
	lua_pushliteral(thread, "__index");
	lua_pushvalue(thread, LUA_GLOBALSINDEX);
	lua_settable(thread, -3);
	lua_setmetatable(thread, -2);
	lua_replace(thread, LUA_GLOBALSINDEX);
	setThreadIdentity(thread, Security::GameScript);

	script->assoc.get<Lua::ThreadRef::NodePtr>() = Lua::ThreadRef::Node::create(thread);

	Lua::ObjectBridge::push(thread, script);
	lua_setfield(thread, LUA_GLOBALSINDEX, "script");

	std::string name = std::string("=") + script->getFullName();

	int loadResult = luaL_loadbuffer(thread, code->c_str(), code->length(), name.c_str());
	if (loadResult)
	{
		StandardOut::singleton()->print(MESSAGE_ERROR, Lua::tostringOrEmpty(thread, -1));
		lua_pop(thread, 1);
	}
	else
	{
		resume(thread, 0);
	}

	lua_settop(thread, 0);
}

namespace RBX
{
	Reflection::BoundProp<bool, true> ScriptContext::propScriptsDisabled("ScriptsDisabled", "State",
	    &ScriptContext::scriptsDisabled, &ScriptContext::onChangedScriptEnabled, Reflection::PropertyDescriptor::UI);
}

RBX::ScriptContext::ScriptContext()
    : globalState(NULL),
      scripts(std::less<Script*>()),
      nextPendingScripts(boost::posix_time::second_clock::local_time()),
      scriptsDisabled(false),
      exeTime0(0),
      exeTime1(0),
      exeState(0)
{
	setName("Script Context");
}

RBX::ScriptContext::~ScriptContext() {}

namespace RBX
{
	// Lua stats(): returns the Stats service after a permission check.
	int ScriptContext::stats(lua_State* L)
	{
		Security::Context::current().requirePermission((Security::Permissions)1, "Stats");
		lua_pushlightuserdata(L, RBX_LUA_GLOBAL_SCRIPTCONTEXT);
		lua_gettable(L, LUA_GLOBALSINDEX);
		Instance* instance = (Instance*)lua_touserdata(L, -1);
		lua_pop(L, 1);
		Lua::SharedPtrBridge<Reflection::DescribedBase>::push(
		    L, shared_from(ServiceProvider::create<Stats::StatsService>(instance)));
		return 1;
	}
}

struct S;

int __cdecl invoke(S* s, int x)
{
	return (*reinterpret_cast<int(__cdecl**)(int)>(s))(x);
}

using namespace RBX::Lua;
using namespace RBX::Reflection;
using namespace RBX::Soundscape;

template <>
inline bool RBX::Reflection::TypedPropertyDescriptor<int>::equalValues(
    const RBX::Reflection::DescribedBase* a, const RBX::Reflection::DescribedBase* b) const
{
	return getValue(a) == getValue(b);
}

// Pushes a reflected property value onto the Lua stack according to its type.
static void pushLuaValue(ConstProperty p, lua_State* L)
{
	if (p.getDescriptor().type == Type::singleton<int>())
	{
		lua_pushinteger(L, p.getValue<int>());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<bool>())
	{
		lua_pushboolean(L, p.getValue<bool>());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<float>())
	{
		lua_pushnumber(L, p.getValue<float>());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<double>())
	{
		lua_pushnumber(L, p.getValue<double>());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<std::string>())
	{
		lua_pushstring(L, p.getStringValue().c_str());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<boost::shared_ptr<Instance> >())
	{
		ObjectBridge::push(L, p.getValue<boost::shared_ptr<Instance> >());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<boost::shared_ptr<DescribedBase> >())
	{
		ObjectBridge::push(L, p.getValue<boost::shared_ptr<DescribedBase> >());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<G3D::Vector3>())
	{
		Vector3Bridge::pushVector3(L, p.getValue<G3D::Vector3>());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<G3D::CoordinateFrame>())
	{
		CoordinateFrameBridge::pushCoordinateFrame(L, p.getValue<G3D::CoordinateFrame>());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<G3D::Color3>())
	{
		Color3Bridge::pushColor3(L, p.getValue<G3D::Color3>());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<BrickColor>())
	{
		BrickColorBridge::pushNewObject(L, p.getValue<BrickColor>());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<ContentId>())
	{
		lua_pushstring(L, p.getStringValue().c_str());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<FunctionRef>())
	{
		lua_pushfunction(L, p.getValue<FunctionRef>());
		return;
	}

	if (p.getDescriptor().type ==
	    Type::singleton<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >())
	{
		boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > objects =
		    p.getValue<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >();
		if (objects)
		{
			std::vector<boost::shared_ptr<Instance> >::const_iterator iter = objects->begin();
			std::vector<boost::shared_ptr<Instance> >::const_iterator end = objects->end();

			lua_createtable(L, end - iter, 0);

			for (int i = 1; iter != end; i++)
			{
				ObjectBridge::push(L, *iter);
				lua_rawseti(L, -2, i);
				++iter;
			}
		}
		else
		{
			lua_newtable(L);
		}
		return;
	}

	PropertyDescriptor& descriptor = const_cast<PropertyDescriptor&>(p.getDescriptor());
	EnumPropertyDescriptor* enumDesc = dynamic_cast<EnumPropertyDescriptor*>(&descriptor);
	if (enumDesc)
	{
		int val = enumDesc->getEnumValue(p.getInstance());
		for (std::vector<const EnumDescriptor::Item*>::const_iterator it = enumDesc->enumDescriptor.begin();
		    it != enumDesc->enumDescriptor.end(); ++it)
		{
			if ((*it)->value == val)
			{
				EnumItem::push(L, *it);
				return;
			}
		}
		lua_pushinteger(L, val);
		return;
	}

	RefPropertyDescriptor* refDesc = dynamic_cast<RefPropertyDescriptor*>(&descriptor);
	if (refDesc)
	{
		DescribedBase* ref = refDesc->getRefValue(p.getInstance());

		if (ref)
			ObjectBridge::push(L, static_cast<Instance*>(ref)->shared_from_this());
		else
			ObjectBridge::push(L, boost::shared_ptr<Instance>());

		return;
	}

	throw std::runtime_error(
	    G3D::format("Unable to get property %s, type %s", descriptor.name.c_str(), descriptor.type.name.c_str()));
}

// Sets a reflected property from a Lua stack value according to the property's type.
static void assignLuaValue(Property p, lua_State* L, int index)
{
	if (p.getDescriptor().type == Type::singleton<int>())
	{
		p.setValue<int>(lua_tointeger(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<bool>())
	{
		p.setValue<bool>(lua_toboolean(L, index) != 0);
		return;
	}

	if (p.getDescriptor().type == Type::singleton<float>())
	{
		p.setValue<float>(tonumberClamped(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<double>())
	{
		p.setValue<double>(tonumberClamped(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<std::string>())
	{
		p.setValue<std::string>(tostringChecked(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<FunctionRef>())
	{
		p.setValue(FunctionRef(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<boost::shared_ptr<Instance> >())
	{
		p.setValue(ObjectBridge::getInstance(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<boost::shared_ptr<DescribedBase> >())
	{
		p.setValue(ObjectBridge::getPtr(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<G3D::Vector3>())
	{
		p.setValue(Vector3Bridge::getObject(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<G3D::CoordinateFrame>())
	{
		p.setValue(CoordinateFrameBridge::getObject(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<G3D::Color3>())
	{
		p.setValue(Color3Bridge::getObject(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<BrickColor>())
	{
		p.setValue(BrickColorBridge::getObject(L, index));
		return;
	}

	if (dynamic_cast<const TypedPropertyDescriptor<SoundId>*>(&p.getDescriptor()))
	{
		p.setValue<SoundId>(ContentId(tostringChecked(L, index)));
		return;
	}

	if (dynamic_cast<const TypedPropertyDescriptor<TextureId>*>(&p.getDescriptor()))
	{
		p.setValue<TextureId>(ContentId(tostringChecked(L, index)));
		return;
	}

	if (const EnumPropertyDescriptor* enumDesc = dynamic_cast<const EnumPropertyDescriptor*>(&p.getDescriptor()))
	{
		const EnumDescriptor::Item* item;
		if (Bridge<EnumDescriptorItemPtr, false>::getValue(L, index, item))
		{
			if (!enumDesc->setEnumItem(p.getInstance(), *item))
				throw std::runtime_error(
				    G3D::format("Invalid type %s for enum %s", item->owner.name.c_str(), enumDesc->name.c_str()));
		}
		else if (lua_isnumber(L, index))
		{
			if (!enumDesc->setEnumValue(p.getInstance(), lua_tointeger(L, index)))
				throw std::runtime_error(
				    G3D::format("Invalid value %d for enum %s", lua_tointeger(L, index), enumDesc->name.c_str()));
		}
		else if (lua_isstring(L, index))
		{
			if (!enumDesc->setStringValue(p.getInstance(), lua_tostring(L, index)))
				throw std::runtime_error(
				    G3D::format("Invalid value \"%s\" for enum %s", lua_tostring(L, index), enumDesc->name.c_str()));
		}
		else
		{
			throw std::runtime_error(G3D::format("Invalid value for enum %s", enumDesc->name.c_str()));
		}
		return;
	}

	if (const RefPropertyDescriptor* refDesc = dynamic_cast<const RefPropertyDescriptor*>(&p.getDescriptor()))
	{
		boost::shared_ptr<Instance> value = ObjectBridge::getInstance(L, index);
		refDesc->setRefValue(p.getInstance(), value.get());
		return;
	}

	const PropertyDescriptor& descriptor = p.getDescriptor();
	throw std::runtime_error(
	    G3D::format("Unable to set property %s, type %s", descriptor.name.c_str(), descriptor.type.name.c_str()));
}

// a lot of stack space gets wasted for some reason

// INFERRED: the body at 0x49eef0 only runs the Network::Peer base constructor and stores vtable

namespace R = RBX::Reflection;

typedef boost::_bi::bind_t<void, boost::_mfi::mf0<void, RBX::ScriptContext>,
    boost::_bi::list1<boost::_bi::value<boost::shared_ptr<RBX::ScriptContext> > > >
    ScriptContextSharedBind;

#ifdef SCRIPTCONTEXT_HEADER_DECLARES_ONHOOK
// 008346a8 (runtime_error(const string&) 00409d50, _CxxThrowException with 008d1bc8). INFERRED: the name onHook.
#endif

namespace RBX
{
	template <>
	template <>
	inline boost::shared_ptr<Reflection::Metadata::Properties>
	Creatable<Instance>::create<Reflection::Metadata::Properties>()
	{
		return boost::shared_ptr<Reflection::Metadata::Properties>(new Reflection::Metadata::Properties(), Deleter());
	}

	// Lua loadfile(): administrator only; compiles a content file and returns it or nil and an error.
	int ScriptContext::loadfile(lua_State* thread)
	{
		Security::Context::current().requirePermission(Security::Administrator, "loadfile");
		ContentId id(Lua::safe_lua_tostring(thread, -1));
		const std::string& file = ServiceProvider::create<ContentProvider>(&getContext(thread))->getFile(id);
		int results;
		if (luaL_loadfile(thread, file.c_str()) == 0)
			results = 1;
		else
		{
			lua_pushnil(thread);
			lua_insert(thread, -2);
			results = 2;
		}
		return results;
	}
}

// Gives a thread its own globals table that falls back to the shared globals.
void ScriptContext::sandboxThread(lua_State* thread)
{
	lua_newtable(thread);
	lua_newtable(thread);
	lua_pushliteral(thread, "__index");
	lua_pushvalue(thread, LUA_GLOBALSINDEX);
	lua_settable(thread, -3);
	lua_setmetatable(thread, -2);
	lua_replace(thread, LUA_GLOBALSINDEX);
}

int ScriptContext::tick(lua_State* L)
{
	lua_pushnumber(L, G3D::System::getTick());
	return 1;
}

// Lua delay(): schedules a function to run after the given number of seconds.
int ScriptContext::delay(lua_State* thread)
{
	if (lua_gettop(thread) < 2)
		throw std::runtime_error("delay function requires 2 arguments");

	double timout = lua_tonumber(thread, 1);

	Lua::ThreadRef functor(lua_newthread(thread));

	lua_pushvalue(thread, 2);
	lua_xmove(thread, functor.thread(), 1);

	getContext(thread).yieldEvent->queueWaiter(functor.thread(), timout);

	lua_pop(thread, 1);
	return 0;
}

// Lua wait(): queues the current thread to resume later and yields it.
int ScriptContext::wait(lua_State* thread)
{
	double timout = lua_tonumber(thread, 1);
	getContext(thread).yieldEvent->queueWaiter(thread, timout);
	return lua_yield(thread, 0);
}

void ScriptContext::onEvent(const RunService* source, RunTransition event)
{
	if (globalState)
		lua_gc(globalState, LUA_GCCOLLECT, 0);
}

// INFERRED: 00976b78 is a file-scope long of this unit: the timeout hook 005ae230 errors while it is > 0
static long timedOutScripts;

// (INFERRED name onHook) on getContext(L) (inlined: lightuserdata 0x43, lua_gettable
void ScriptContext::scriptHook(lua_State* L, lua_Debug* ar)
{
	if (*static_cast<volatile long*>(&timedOutScripts) > 0)
		getContext(L).onHook(L, ar);
}

// Sets an xtime to the current time plus the given number of milliseconds.
// INFERRED: a file-local copy of boost 1.34 libs/thread/src/timeconv.inl to_time(int milliseconds, xtime&) (that
static inline void to_time(int milliseconds, boost::xtime& xt)
{
	boost::xtime_get(&xt, boost::TIME_UTC);
	xt.sec += (milliseconds / 1000);
	xt.nsec += ((milliseconds % 1000) * 1000000);
	if (xt.nsec >= static_cast<int>(1000000000))
	{
		++xt.sec;
		xt.nsec -= 1000000000;
	}
}

// Watchdog thread loop that flags a script as timed out once it runs past its time limit.
// INFERRED name: watchdog, the "ScriptContext Timeout" thread.
void ScriptContext::watchdog()
{
	double timeout = exeTime0;

	while (getParent())
	{
		{
			boost::mutex::scoped_lock lock(exeMutex);

			if (timeout > 0)
			{
				boost::xtime xt;
				to_time(std::max(1, static_cast<int>(timeout * 1010.0)), xt);
				exeCondition.timed_wait(lock, xt);
			}
			else
			{
				exeCondition.wait(lock);
			}
		}

		boost::mutex::scoped_lock lock(exeMutex);

		if (exeTime0 != 0)
		{
			timeout = exeTime1 - G3D::System::getLocalTime();

			if (timeout <= 0)
			{
				timeout = exeTime0;

				if (InterlockedExchange(reinterpret_cast<volatile long*>(&exeState), 1) == 0)
					InterlockedIncrement(&timedOutScripts);
			}
		}
		else
		{
			timeout = -1.0;
		}
	}
}

// Each heartbeat renews the script time limit and periodically starts pending scripts.
void ScriptContext::onEvent(const RunService* source, Heartbeat event)
{
	if (exeTime0 > 0)
		exeTime1 = G3D::System::getLocalTime() + exeTime0;

	if (InterlockedExchange(reinterpret_cast<volatile long*>(&exeState), 0) == 1)
		InterlockedDecrement(&timedOutScripts);

	boost::posix_time::ptime t(boost::posix_time::second_clock::local_time());

	if (t >= nextPendingScripts)
	{
		startPendingScripts();
		nextPendingScripts = boost::posix_time::second_clock::local_time() + boost::posix_time::seconds(1);
	}

	if (yieldEvent)
		yieldEvent->resume(event);

	if (globalState)
		lua_gc(globalState, LUA_GCSTEP, 1);
}

// Starts every queued script, unless scripts are disabled.
void ScriptContext::startPendingScripts()
{
	if (!scriptsDisabled)
	{
		std::vector<boost::shared_ptr<Script> > copy(pendingScripts);
		pendingScripts.erase(pendingScripts.begin(), pendingScripts.end());
		std::for_each(copy.begin(), copy.end(), boost::bind(&ScriptContext::startScript, this, _1));
	}
}

// Tags a thread with its security identity and opens extra libraries it is allowed to use.
void ScriptContext::setThreadIdentity(lua_State* thread, Security::Identities identity)
{
	lua_pushlightuserdata(thread, RBX_LUA_GLOBAL_IDENTITY);
	lua_pushinteger(thread, identity);
	lua_settable(thread, LUA_GLOBALSINDEX);

	if (DebugSettings::singleton().ioEnabled)
	{
		lua_pushcfunction(thread, luaopen_io);
		lua_pushstring(thread, LUA_IOLIBNAME);
		lua_call(thread, 1, 0);
	}

	lua_pushstring(thread, "settings");
	lua_pushcfunction(thread, ScriptContext::settings);
	lua_settable(thread, LUA_GLOBALSINDEX);
}

// Lua settings(): administrator only; returns the global settings object.
int ScriptContext::settings(lua_State* thread)
{
	Security::Context::current().requirePermission(Security::Administrator, "settings()");
	Lua::ObjectBridge::push(thread, GlobalSettings::singleton());
	return 1;
}

ScriptContext::ScriptImpersonator::ScriptImpersonator(lua_State* thread)
    : Security::Impersonator(getThreadIdentity(thread))
{
}

namespace RBX
{
	namespace Lua
	{
		// Formats an enum item as "Enum.Type.Name" for Lua tostring.
		template <>
		int Bridge<EnumDescriptorItemPtr, false>::on_tostring(const EnumDescriptorItemPtr& object, lua_State* L)
		{
			std::string name = G3D::format("Enum.%s.%s", object->owner.name.c_str(), object->name.c_str());
			lua_pushstring(L, name.c_str());
			return 1;
		}

		template <>
		int Bridge<AllEnumDescriptorsPtr, false>::on_tostring(const AllEnumDescriptorsPtr& object, lua_State* L)
		{
			lua_pushstring(L, "Enums");
			return 1;
		}

		template <>
		int Bridge<EnumDescriptorPtr, false>::on_tostring(const EnumDescriptorPtr& object, lua_State* L)
		{
			lua_pushstring(L, object->name.c_str());
			return 1;
		}
	}

	boost::function0<void> background_function(
	    const boost::function0<void>& threadfunc, const char* name, int priority);

	// Sets the script time limit and starts the watchdog thread when one is needed.
	void ScriptContext::setTimeout(double seconds)
	{
		boost::mutex::scoped_lock lock(exeMutex);

		exeTime0 = seconds;
		exeTime1 = (exeTime0 != 0) ? G3D::System::getLocalTime() + exeTime0 : 0.0;

		if (exeTime0 != 0)
		{
			if (!exeThread)
			{
				exeThread.reset(new boost::thread(background_function(
				    boost::bind(&ScriptContext::watchdog, shared_from(this)), "ScriptContext Timeout", 0)));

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

// Lua print(): joins the arguments with tostring and writes them to the output.
int ScriptContext::print(lua_State* L)
{
	std::string msg;
	int top = lua_gettop(L);

	lua_getglobal(L, "tostring");

	for (int i = 1; i <= top; i++)
	{
		if (i > 1)
			msg += ' ';

		lua_pushvalue(L, -1);
		lua_pushvalue(L, i);
		lua_call(L, 1, 1);

		const char* str = lua_tostring(L, -1);

		if (!str)
			throw std::runtime_error("'tostring' must return a string to 'print'");

		msg += str;

		if (i > 1)
			fputs("\t", stdout);

		lua_pop(L, 1);
	}

	StandardOut::singleton()->print(MESSAGE_OUTPUT, msg.c_str());

	return 0;
}

namespace R = RBX::Reflection;

#ifdef SCRIPTCONTEXT_HEADER_DECLARES_ONHOOK
// 008346a8 (runtime_error(const string&) 00409d50, _CxxThrowException with 008d1bc8). INFERRED: the name onHook.
#endif

namespace RBX
{
	// Lua debug hook that aborts game scripts once execution has timed out.
	void ScriptContext::onHook(lua_State* L, lua_Debug* ar)
	{
		if (exeState)
		{
			if (Security::Context::current().identity == Security::GameScript)
				throw std::runtime_error("Game script timout");
		}
	}
}

static int contextCount = 0;
bool vvvvv;

// Opens one Lua library by calling its loader with the library name.
static inline void _openLibInline(lua_State* L, lua_CFunction f, const char* name)
{
	lua_pushcfunction(L, f);
	lua_pushstring(L, name);
	lua_call(L, 1, 0);
}

// Lua panic handler: logs the error and crashes on purpose.
static int panic(lua_State* L)
{
	StandardOut::singleton()->print(MESSAGE_ERROR, "Unprotected error in call to Lua API (%s)\n", lua_tostring(L, -1));
	RBXCRASH();
	return 0;
}

// Creates the Lua state, loads libraries and installs the Roblox globals.
void ScriptContext::openState()
{
	if (!globalState)
	{
		// INFERRED: dead debug-API references kept by the original (target tests a global flag, then calls each with
		// NULLs)
		if (vvvvv)
		{
			lua_getstack(NULL, NULL, NULL);
			lua_getinfo(NULL, NULL, NULL);
			lua_getlocal(NULL, NULL, NULL);
			lua_setlocal(NULL, NULL, NULL);
			lua_getupvalue(NULL, NULL, NULL);
			lua_setupvalue(NULL, NULL, NULL);
			lua_sethook(NULL, NULL, NULL, NULL);
			lua_gethook(NULL);
			lua_gethookmask(NULL);
			lua_gethookcount(NULL);
		}

		allocator.reset(new LuaAllocator());
		lua_State* L = lua_newstate(LuaAllocator::alloc, allocator.get());
		globalState = L;
		if (!globalState)
			throw std::runtime_error("Failed to create Lua state");
		contextCount++;
		lua_atpanic(L, panic);
		lua_pushlightuserdata(globalState, RBX_LUA_GLOBAL_SCRIPTCONTEXT);
		lua_pushlightuserdata(globalState, this);
		lua_settable(globalState, LUA_GLOBALSINDEX);
		lua_pop(globalState, luaopen_base(globalState));
		_openLibInline(globalState, luaopen_string, LUA_STRLIBNAME);
		_openLibInline(globalState, luaopen_math, LUA_MATHLIBNAME);
		_openLibInline(globalState, luaopen_table, LUA_TABLIBNAME);
		Lua::Enums::registerClass(globalState);
		Lua::Enum::registerClass(globalState);
		Lua::EnumItem::registerClass(globalState);
		Lua::ObjectBridge::registerClass(globalState);
		Lua::SignalBridge::registerClass(globalState);
		Lua::SignalConnectionBridge::registerClass(globalState);
		Lua::CoordinateFrameBridge::registerClass(globalState);
		Lua::Vector3Bridge::registerClass(globalState);
		Lua::Color3Bridge::registerClass(globalState);
		Lua::BrickColorBridge::registerClass(globalState);
		Lua::ThreadRef::NodeBridge::registerClass(globalState);
		Lua::Enums::registerClassLibrary(globalState);
		Lua::Enum::registerClassLibrary(globalState);
		Lua::EnumItem::registerClassLibrary(globalState);
		Lua::CoordinateFrameBridge::registerClassLibrary(globalState);
		Lua::Vector3Bridge::registerClassLibrary(globalState);
		Lua::Color3Bridge::registerClassLibrary(globalState);
		Lua::BrickColorBridge::registerClassLibrary(globalState);
		Lua::ObjectBridge::registerClassLibrary(globalState);
		Lua::ObjectBridge::registerInstanceClassLibrary(globalState);
		Lua::SignalBridge::registerClassLibrary(globalState);
		Lua::ThreadRef::Node::create(globalState);
		lua_pushstring(globalState, "game");
		Lua::ObjectBridge::push(globalState, getRootAncestor()->shared_from_this());
		lua_settable(globalState, LUA_GLOBALSINDEX);
		lua_pushstring(globalState, "workspace");
		Lua::ObjectBridge::push(globalState, ServiceProvider::find<Workspace>(this)->shared_from_this());
		lua_settable(globalState, LUA_GLOBALSINDEX);
		lua_pushstring(globalState, "shared");
		lua_newtable(globalState);
		lua_settable(globalState, LUA_GLOBALSINDEX);
		lua_pushstring(globalState, "print");
		lua_pushcfunction(globalState, ScriptContext::print);
		lua_settable(globalState, LUA_GLOBALSINDEX);
		lua_pushstring(globalState, "tick");
		lua_pushcfunction(globalState, ScriptContext::tick);
		lua_settable(globalState, LUA_GLOBALSINDEX);
		lua_pushstring(globalState, "time");
		lua_pushcfunction(globalState, ScriptContext::time);
		lua_settable(globalState, LUA_GLOBALSINDEX);
		lua_pushstring(globalState, "wait");
		lua_pushcfunction(globalState, ScriptContext::wait);
		lua_settable(globalState, LUA_GLOBALSINDEX);
		lua_pushstring(globalState, "delay");
		lua_pushcfunction(globalState, ScriptContext::delay);
		lua_settable(globalState, LUA_GLOBALSINDEX);
		lua_pushstring(globalState, "printidentity");
		lua_pushcfunction(globalState, ScriptContext::printidentity);
		lua_settable(globalState, LUA_GLOBALSINDEX);
		lua_pushstring(globalState, "dofile");
		lua_pushcfunction(globalState, ScriptContext::dofile);
		lua_settable(globalState, LUA_GLOBALSINDEX);
		lua_pushstring(globalState, "loadfile");
		lua_pushcfunction(globalState, ScriptContext::loadfile);
		lua_settable(globalState, LUA_GLOBALSINDEX);
		lua_pushstring(globalState, "stats");
		lua_pushcfunction(globalState, ScriptContext::stats);
		lua_settable(globalState, LUA_GLOBALSINDEX);
		lua_pushstring(globalState, "version");
		lua_pushcfunction(globalState, getVersion);
		lua_settable(globalState, LUA_GLOBALSINDEX);
		Lua::Enums::declareAllEnums(globalState);
		yieldEvent.reset(new Lua::YieldingThreads(this));

		// INFERRED: target tests the member at +0x1cc (exeThread in script/ScriptContext.h) and calls lua_sethook(L,
		// hook 005ae230, LUA_MASKCOUNT, 1000)
		if (exeThread)
			lua_sethook(globalState, ScriptContext::scriptHook, LUA_MASKCOUNT, 1000);
	}
}

namespace RBX
{
	int getVersion(lua_State* L)
	{
		lua_pushstring(L, Network::API::version.c_str());
		return 1;
	}
}

void RBX::ScriptContext::onChangedScriptEnabled(const Reflection::PropertyDescriptor&)
{
	if (scriptsDisabled)
		startPendingScripts();
}

// INFERRED: caller (CRobloxTreeCtrl::OnLButtonDblClk) declares the result as shared_ptr<Instance>; Script* converts
// implicitly.

namespace RBX
{
	template <typename Associated>
	template <typename U>
	bool Association<Associated>::contains() const
	{
		return items.size() > AssociationItemIndex<Associated, U>::get(count()) &&
		    items[AssociationItemIndex<Associated, U>::get(count())] != NULL;
	}

	// Deletes the associated item of one type, if present.
	template <typename Associated>
	template <typename U>
	void Association<Associated>::remove()
	{
		if (items.size() > AssociationItemIndex<Associated, U>::get(count()))
		{
			delete items[AssociationItemIndex<Associated, U>::get(count())];
			items[AssociationItemIndex<Associated, U>::get(count())] = NULL;
		}
	}
}

// Releases all Lua thread references held for a script.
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

// Tears down the Lua state, releasing every script and reference first.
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
				StandardOut::singleton()->print(
				    MESSAGE_ERROR, "Script memory leaks: %d bytes, %d blocks", heapSize, heapCount);
		}

		globalState = NULL;
	}
}

// Forgets a script, releasing its thread and removing it from the pending queue.
void ScriptContext::removeScript(Script* script)
{
	if (scripts.erase(script))
	{
		disassociateState(script);

		std::vector<boost::shared_ptr<Script> >::iterator it =
		    std::find(pendingScripts.begin(), pendingScripts.end(), shared_from(script));
		if (it != pendingScripts.end())
			pendingScripts.erase(it);
	}
}

// Logs a script error, with a stack trace when stack tracing is enabled.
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
						StandardOut::singleton()->print(
						    MESSAGE_INFO, "%s, line %d - %s %s", source, ar.currentline, ar.namewhat, ar.name);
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

// Moves run-service listeners and the stats item when the context changes place.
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

// Pushes each value of a collection onto the Lua stack and returns the count.
static size_t pushArguments(const Reflection::ValueCollection& arguments, lua_State* thread)
{
	size_t result = 0;
	for (Reflection::ValueCollection::const_iterator it = arguments.begin(), end = arguments.end(); it != end; ++it)
		result += Lua::LuaArguments2008::push(*it, thread);

	return result;
}

namespace RBX
{
	void readReturnValues(std::auto_ptr<std::vector<Reflection::Value> >& values, lua_State* L, unsigned int count);
}

// Runs script text in a new thread with arguments and returns its results.
std::auto_ptr<Reflection::ValueCollection> ScriptContext::executeInNewThread(
    Security::Identities identity, const char* script, const char* name, const Reflection::ValueCollection& arguments)
{
	std::auto_ptr<Reflection::ValueCollection> result;
	executeInNewThread(identity, script, name, boost::bind(&pushArguments, boost::cref(arguments), _1),
	    boost::bind(&readReturnValues, boost::ref(result), _1, _2));
	return result;
}

// INFERRED: 005b03b0 binds two trivial free functions, identical-code folded in the client: readResults 0047d410
static size_t pushNoArguments(lua_State*)
{
	return 0;
}

static void readNoResults(lua_State*, size_t) {}

void ScriptContext::executeInNewThread(Security::Identities identity, const char* script, const char* name)
{
	executeInNewThread(identity, script, name, boost::bind(&pushNoArguments, _1), boost::bind(&readNoResults, _1, _2));
}

// Pushes arguments, resumes the thread and hands the return values to a reader.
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
		std::string err = Lua::tostringOrEmpty(thread, -1);
		lua_settop(thread, 0);
		throw std::runtime_error(err);
	}
}

// Creates a thread for an identity, compiles the script into it and runs it.
void ScriptContext::executeInNewThread(Security::Identities identity, const char* script, const char* name,
    PushArgumentsClosure pushArguments, ReadResultsClosure readResults)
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
		std::string err = Lua::tostringOrEmpty(newThread, -1);
		lua_pop(newThread, 1);

		StandardOut::singleton()->print(MESSAGE_ERROR, err.c_str());
		throw std::runtime_error(err);
	}

	resume(newThread, pushArguments, readResults);
}

// Calls a Lua function with a value collection and returns its results.
std::auto_ptr<Reflection::ValueCollection> ScriptContext::call(
    const Lua::FunctionRef& function, const Reflection::ValueCollection& arguments)
{
	std::auto_ptr<Reflection::ValueCollection> result;
	call(function, boost::bind(&pushArguments, boost::cref(arguments), _1),
	    boost::bind(&readReturnValues, boost::ref(result), _1, _2));
	return result;
}

namespace RBX
{
	namespace Lua
	{
		int LuaArguments2008::push(const Reflection::Value& value, lua_State* const L)
		{
			if (value.isVoid())
				return 0;

			if (value.isType<int>())
			{
				lua_pushinteger(L, value.cast<int>());
				return 1;
			}
			if (value.isType<bool>())
			{
				lua_pushboolean(L, value.cast<bool>());
				return 1;
			}
			if (value.isType<float>())
			{
				lua_pushnumber(L, value.cast<float>());
				return 1;
			}
			if (value.isType<double>())
			{
				lua_pushnumber(L, value.cast<double>());
				return 1;
			}
			if (value.isType<FunctionRef>())
			{
				lua_pushfunction(L, value.cast<const FunctionRef&>());
				return 1;
			}
			if (value.isType<std::string>())
			{
				lua_pushstring(L, value.cast<const std::string&>().c_str());
				return 1;
			}
			if (value.isType<G3D::Vector3>())
			{
				Vector3Bridge::pushVector3(L, value.cast<const G3D::Vector3&>());
				return 1;
			}
			if (value.isType<G3D::CoordinateFrame>())
			{
				CoordinateFrameBridge::pushCoordinateFrame(L, value.cast<const G3D::CoordinateFrame&>());
				return 1;
			}
			if (value.isType<G3D::Color3>())
			{
				Color3Bridge::pushColor3(L, value.cast<const G3D::Color3&>());
				return 1;
			}
			if (value.isType<BrickColor>())
			{
				BrickColorBridge::pushNewObject(L, value.cast<const BrickColor&>());
				return 1;
			}
			if (value.isType<ContentId>())
			{
				lua_pushstring(L, value.cast<const ContentId&>().toString().c_str());
				return 1;
			}
			if (value.isType<boost::shared_ptr<Instance> >())
			{
				ObjectBridge::push(L, value.cast<const boost::shared_ptr<Instance> &>());
				return 1;
			}
			if (value.isType<boost::shared_ptr<Reflection::DescribedBase> >())
			{
				ObjectBridge::push(L, value.cast<const boost::shared_ptr<Reflection::DescribedBase> &>());
				return 1;
			}
			if (value.isType<Reflection::ValueCollection>())
			{
				const Reflection::ValueCollection& v = value.cast<const Reflection::ValueCollection&>();
				return pushTable(v.begin(), v.end(), L);
			}
			if (value.isType<Reflection::Tuple>())
			{
				const Reflection::Tuple& tuple = value.cast<const Reflection::Tuple&>();
				int count = 0;
				for (Reflection::ValueCollection::const_iterator it = tuple.values.begin(), end = tuple.values.end(); it != end; ++it)
					count += push(*it, L);
				return count;
			}
			if (value.isType<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >())
			{
				boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > v =
				    value.cast<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >();
				if (v)
					return pushTable(v->begin(), v->end(), L);
				lua_createtable(L, 0, 0);
				return 1;
			}
			return 0;
		}
	}
}
