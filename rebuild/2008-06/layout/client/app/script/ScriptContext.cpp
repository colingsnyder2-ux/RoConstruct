#include "util/NativeContentProvider.h"
#include "script/ScriptContext.h"
#include "lauxlib.h"
#include "script/ScriptEvent.h"
#include "util/RunStateOwner.h"
#include "util/StandardOut.h"

namespace RBX {
namespace Lua {
const char* safe_lua_tostring(lua_State* thread, int index)
{
    const char* value = lua_tolstring(thread, index, 0);
    if (!value) {
        std::string message("String expected");
        throw std::runtime_error(message);
    }
    return value;
}
}

inline ScriptContext& ScriptContext::getContext(lua_State* thread)
{
    lua_pushlightuserdata(thread, RBX_LUA_GLOBAL_SCRIPTCONTEXT);
    lua_gettable(thread, LUA_GLOBALSINDEX);
    ScriptContext* context = static_cast<ScriptContext*>(lua_touserdata(thread, -1));
    lua_pop(thread, 1);
    return *context;
}

// 005a92d0: global 'time' (openState 005aefa0). getContext inlined (lightuserdata 0x43, LUA_GLOBALSINDEX gettable,
// touserdata -1, settop -2), then lua_pushnumber of runService (+0x1a0) gameTime (+0x1b8).
int ScriptContext::time(lua_State* L)
{
    lua_pushnumber(L, getContext(L).runService->gameTime());
    return 1;
}

// security/SecurityContext.h declares Context::identity public: the target reads it directly (mov ecx,[eax] after
// current() 00493760).
// 005add30: global 'printidentity' (openState 005aefa0). lua_isstring(L, -1) (00611eb0) selects
// "%s %d" (008346e0) with lua_tostring(L, -1), else "Current identity is %d" (008346c8); both MESSAGE_OUTPUT with
// Security::Context::current() 00493760 identity (+0).
int ScriptContext::printidentity(lua_State* L)
{
    if (lua_isstring(L, -1))
        StandardOut::singleton()->print(MESSAGE_OUTPUT, "%s %d", lua_tostring(L, -1), Security::Context::current().identity);
    else
        StandardOut::singleton()->print(MESSAGE_OUTPUT, "Current identity is %d", Security::Context::current().identity);
    return 0;
}

int ScriptContext::loadfile(lua_State* thread)
{
    Security::Context::current().requirePermission(Security::Administrator, "loadfile");
    ContentId id(Lua::safe_lua_tostring(thread, -1));
    const std::string& file = ServiceProvider::create<ContentProvider>(&getContext(thread))->getFile(id);
    int results;
    if (luaL_loadfile(thread, file.c_str()) == 0) results = 1;
    else {
        lua_pushnil(thread);
        lua_insert(thread, -2);
        results = 2;
    }
    return results;
}

int ScriptContext::dofile(lua_State* thread)
{
    Security::Context::current().requirePermission(Security::Administrator, "dofile");
    const char* path = luaL_optstring(thread, 1, 0);
    int top = lua_gettop(thread);
    ContentId id(path);
    const std::string& file = ServiceProvider::create<ContentProvider>(&getContext(thread))->getFile(id);
    if (luaL_loadfile(thread, file.c_str()) != 0) lua_error(thread);
    lua_call(thread, 0, LUA_MULTRET);
    return lua_gettop(thread) - top;
}

// Near miss in the batch 42 scratch measurement: the timeout check
// matches once exeState is read as volatile (the target loads it with mov/test; exeState is shared with the watchdog
// through InterlockedExchange 005ab66b), the rest differs only in register allocation (thread in ebx, the lua_resume
// result kept in ebp; the candidate spills it).
// 005ae0d0: donor ScriptContext::resume(thread, narg) with the 2008 timeout check inside the impersonator scope:
// exeState (+0x1c8) set and Security::Context::current() identity GameScript (2) -> std::runtime_error("Game script
// timout") 008346a8; lua_resume 00622400; Yield queues the thread on yieldEvent (+0x1a8, queueWaiter 006217d0) unless
// RobloxExtraSpace yieldCaptured (L-0xc, +8); errors go to reportError 005ac610.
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

// 005a9120 ?getThreadCount@ScriptContext@RBX@@QBEIXZ: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
unsigned int RBX::ScriptContext::getThreadCount() const
{
    void* p = globalState;
    if (p != 0) {
        return **(int**)((char*)p - 0xc);
    }
    return 0;
}

// 005aed40: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "util/Name.h"

namespace RBX {

void ScriptContext::call(const Lua::FunctionRef& f, boost::function1<unsigned int, lua_State*, std::allocator<boost::function_base> > pushArguments, boost::function2<void, lua_State*, unsigned int, std::allocator<boost::function_base> > readResults)
{
	if (f.empty())
		throw std::runtime_error("Cannot call a nil function");
	Lua::lua_pushfunction(f.thread(), f);
	resume(f.thread(), pushArguments, readResults);
}

}

// 2008-06 native RBX::ScriptContext::addScript 005b06c0 (script/ScriptContext.cpp unit, inactive).
// Identity: decorated name ?addScript@ScriptContext@RBX@@QAEXPAVScript@2@@Z in work/2008-06/identity-registry.json
// (identity-closure); the body calls std::set<Script*>::insert on this+0x15c (scripts; COMDAT-folded with the
// set<PartInstance*> insert 005e8c40), reads Script::disabled at script+0x158, builds shared_from(script) (folded
// 00618a40) and calls startScript 005affa0 (ScriptContextRecovery_005affa0.cpp). Caller: Workspace script
// registration (AppUnit5A0_2008Workspace.cpp context->addScript). Body follows the donor tools/rbxgs
// script/ScriptContext.cpp.
#include "script/Script.h"

using namespace RBX;

// 005b06c0
void ScriptContext::addScript(Script* script)
{
	if (scripts.insert(script).second == true)
	{
		if (!script->isDisabled())
			startScript(shared_from(script));
	}
}

// 2008-06 native RBX::ScriptContext::startScript 005affa0 (donor tools/rbxgs script/ScriptContext.cpp shape).
#include "LuaBridge2008/LuaBridge2008.h"
#include "LuaBridge2008/LuaInstanceBridge2008.h"
#include "script/ThreadRef.h"
#include "util/standardout.h"
#include "lua/lua.hpp"
#include "lualib.h"
#include <stdexcept>
#include <G3D/format.h>

using namespace RBX;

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

	// INFERRED: the target inlines ScriptContext::sandboxThread here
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

// 2008-06 script/ScriptContext.cpp reflection static: dynamic initializer 007f4f50.  Name and arguments from the 2007
// donor script/ScriptContext.cpp; the 2008 initializer pushes "ScriptsDisabled", "State", +0x1ac, 005b06a0, flags 1.
#include "reflection/reflection.h"

namespace RBX {
	Reflection::BoundProp<bool, true> ScriptContext::propScriptsDisabled("ScriptsDisabled", "State", &ScriptContext::scriptsDisabled, &ScriptContext::onChangedScriptEnabled, Reflection::PropertyDescriptor::UI);   // 00976b7c
}

#include <boost/date_time/posix_time/posix_time.hpp>

RBX::ScriptContext::ScriptContext()
    : globalState(NULL), scripts(std::less<Script*>()),
      nextPendingScripts(boost::posix_time::second_clock::local_time()),
      scriptsDisabled(false), exeTime0(0), exeTime1(0), exeState(0)
{
    setName("Script Context");
}
RBX::ScriptContext::~ScriptContext() {}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::date_time::counted_time_rep<boost::posix_time::millisec_posix_time_system_config>;
template class boost::scoped_ptr<RBX::Lua::YieldingThreads>;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Lua::YieldingThreads::WaitingThread> >;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Script *> >;
template class std::_Container_base_aux_alloc_real<std::allocator<boost::shared_ptr<RBX::Script> > >;
template class std::_Tree<std::_Tset_traits<RBX::Script *,std::less<RBX::Script *>,std::allocator<RBX::Script *>,0> >;
template class std::_Vector_val<RBX::Lua::YieldingThreads::WaitingThread,std::allocator<RBX::Lua::YieldingThreads::WaitingThread> >;
template class std::allocator<RBX::Script *>;
template class std::allocator<std::_Tree_nod<std::_Tset_traits<RBX::Script *,std::less<RBX::Script *>,std::allocator<RBX::Script *>,0> >::_Node *>;

namespace RBX {
int ScriptContext::stats(lua_State* L)
{
    Security::Context::current().requirePermission((Security::Permissions)1, "Stats");
    lua_pushlightuserdata(L, RBX_LUA_GLOBAL_SCRIPTCONTEXT);
    lua_gettable(L, LUA_GLOBALSINDEX);
    Instance* instance = (Instance*)lua_touserdata(L, -1);
    lua_pop(L, 1);
    Lua::SharedPtrBridge<Reflection::DescribedBase>::push(L, shared_from(ServiceProvider::create<Stats::StatsService>(instance)));
    return 1;
}
}

// 005b06c0 ?addScript@ScriptContext@RBX@@QAEXPAVScript@2@@Z: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include <set>
#include <boost/shared_ptr.hpp>




#include <string>
#include <ctype.h>
#include "LuaBridge2008/LuaSignalBridge2008.h"
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "LuaBridge2008/LuaArguments2008.h"
#include "v8tree/Instance.h"

using namespace RBX;
using namespace RBX::Reflection;
using namespace RBX::Lua;

// INFERRED: local declaration of G3D::format to avoid depending on an unknown header path
namespace G3D {
    std::string format(const char* fmt, ...);
}

// INFERRED: unknown callees, declared with the fixed fn_ convention
extern "C" int fn_006124f0(int a1, int a2);
extern "C" int fn_00611e00(int a1, int a2);
extern "C" int fn_00612350(int a1, int a2, int a3);
extern "C" int fn_00611dd0(int a1, int a2);
extern "C" int fn_00612680(int a1, int a2);
extern "C" int __fastcall fn_0056bd10(void* self, int unusedEdx, int a1);
extern "C" const RBX::Name* fn_00554180(const std::string* s);
extern "C" int fn_0061c0e0(lua_State* L);

// INFERRED: raw reflection iterator / property layouts (headers not visible)
struct RawIter3 { void* a; void* b; void* c; };
struct RawPair  { void* a; void* b; };
struct RawProp  { int a; int b; };
struct SignalHolder98 { int a; int b; };

// INFERRED: reflection helper functions declared with fn_ convention
extern "C" RawPair* __fastcall fn_0061ba10(void* container, int unusedEdx, RawIter3* out, const Name* n);
extern "C" int* __fastcall fn_004174b0(void* it, int unusedEdx, void* out);
extern "C" RawIter3* __fastcall fn_0061bb30(void* self, int unusedEdx, RawIter3* out, const Name* n);
extern "C" RawIter3* __fastcall fn_0061bb00(void* self, int unusedEdx, RawIter3* out);
// INFERRED: pushLuaValue is a static function in another TU
extern "C" void fn_0061abe0(RawProp p, lua_State* L);

typedef void* (__thiscall *GetDescriptorFn)(void*);

// INFERRED: ObjectBridge::on_index is not declared in visible headers; using fixed fn_ naming
extern "C" int fn_0061c2c0(const boost::shared_ptr<DescribedBase>& object, const char* name, lua_State* L)
{
    if (!object.get())
        throw std::runtime_error(std::string("The object has been deleted"));

    const Name& n = Name::lookup(name);
    char* obj = (char*)object.get();

    // instance properties
    {
        char* desc = *(char**)(obj + 8);
        void* end = *(void**)(desc + 0x18);
        RawIter3 tmp;
        RawPair* r = fn_0061ba10(desc + 8, 0, &tmp, &n);
        RawIter3 it;
        it.a = obj;
        it.b = r->a;
        it.c = r->b;
        if (it.c != end)
        {
            RawIter3 tmp2;
            int* v = fn_004174b0(&it, 0, &tmp2);
            RawProp p;
            p.a = v[0];
            p.b = v[1];
            fn_0061abe0(p, L);
            return 1;
        }
    }

    // class-level (static) properties
    {
        char* desc = *(char**)(obj + 8);
        void* end = *(void**)(desc + 0x80);
        RawIter3 tmp;
        RawPair* r = fn_0061ba10(desc + 0x70, 0, &tmp, &n);
        RawIter3 it;
        it.a = obj;
        it.b = r->a;
        it.c = r->b;
        if (it.c != end)
        {
            RawIter3 tmp2;
            int* v = fn_004174b0(&it, 0, &tmp2);
            void* key = (void*)v[0];
            lua_pushlightuserdata(L, key);
            fn_006124f0((int)L, -10001);
            if (fn_00611e00((int)L, -1))
                return 1;
            lua_settop(L, -2);
            lua_pushlightuserdata(L, key);
            fn_00612350((int)L, (int)&fn_0061c0e0, 1);
            lua_pushlightuserdata(L, key);
            fn_00611dd0((int)L, -2);
            fn_00612680((int)L, -10001);
            return 1;
        }
    }

    // signals
    {
        RawIter3 it;
        RawIter3 e;
        fn_0061bb30(obj, 0, &it, &n);
        fn_0061bb00(obj, 0, &e);
        if (it.c != e.c)
        {
            RawIter3 tmp2;
            int* v = fn_004174b0(&it, 0, &tmp2);
            int copy[2];
            copy[0] = v[0];
            copy[1] = v[1];
            SignalHolder98 h;
            fn_0056bd10(&h, 0, (int)copy);
            SharedPtrBridge<DescribedBase>::push(L, *(boost::shared_ptr<DescribedBase>*)&h);
            return 1;
        }
    }

    // children
    Instance* instance = dynamic_cast<Instance*>(object.get());
    if (instance)
    {
        Instance* child = instance->findFirstChildByName(std::string(name));
        if (child)
        {
            // INFERRED: original instantiates shared_from<PartInstance> (identical code)
            boost::shared_ptr<DescribedBase> p(shared_from<Instance>(child));
            SharedPtrBridge<DescribedBase>::push(L, p);
            return 1;
        }
    }

    if (&Name::getNullName() == &n)
    {
        std::string s(name);
        s[0] = (char)toupper(name[0]);
        if (s[0] != name[0] && !fn_00554180(&s)->empty())
        {
            return fn_0061c2c0(object, s.c_str(), L);
        }
    }

    // INFERRED: class name lookup through virtual getDescriptor on Instance sub-object
    void* sub = (char*)instance + 0x10;
    GetDescriptorFn f = *(GetDescriptorFn*)(*(char**)sub + 4);
    void* r = f(sub);
    std::string* cname = (std::string*)((char*)r + 8);
    throw std::runtime_error(
        G3D::format("%s is not a valid member of %s", name, cname->c_str()));
}
