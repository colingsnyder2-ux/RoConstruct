// =============================================================================
// ScriptContext__AppUnit5A8_2008ScriptContext.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/script/ScriptContext__AppUnit5A8_2008ScriptContext.cpp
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
#include "lua/LuaBridge.h"
#include "script/LuaAtomicClasses.h"
#include "LuaBridge2008/LuaBridge2008.h"
#include "LuaBridge2008/LuaSignalBridge2008.h"
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "util/StandardOut.h"
#include "v8datamodel/DebugSettings.h"
#include "v8datamodel/GlobalSettings.h"
#include "security/SecurityContext.h"
#include "G3D/System.h"
#include "G3D/format.h"
#include "lua.h"
#include "lualib.h"
#include "script/Script.h"
#include "boost/bind.hpp"
#include <algorithm>

using namespace RBX;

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

size_t ScriptContext::getThreadCount() const
{
    if (globalState)
        return RobloxExtraSpace::get(globalState)->getThreadCount();
    else
        return 0;
}

ScriptContext& ScriptContext::getContext(lua_State* thread)
{
    lua_pushlightuserdata(thread, RBX_LUA_GLOBAL_SCRIPTCONTEXT);
    lua_gettable(thread, LUA_GLOBALSINDEX);
    ScriptContext* sc = static_cast<ScriptContext*>(lua_touserdata(thread, -1));
    lua_pop(thread, 1);
    return *sc;
}

int ScriptContext::tick(lua_State* L)
{
    lua_pushnumber(L, G3D::System::getTick());
    return 1;
}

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

int ScriptContext::wait(lua_State* thread)
{
    double timout = lua_tonumber(thread, 1);
    getContext(thread).yieldEvent->queueWaiter(thread, timout);
    return lua_yield(thread, 0);
}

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

void ScriptContext::onEvent(const RunService* source, RunTransition event)
{
    if (globalState)
        lua_gc(globalState, LUA_GCCOLLECT, 0);
}

// INFERRED: 00976b78 is a file-scope long of this unit: the timeout hook 005ae230 errors while it is > 0
static long timedOutScripts;

// (AppUnit5ACScriptContext.cpp, INFERRED name onHook) on getContext(L) (inlined: lightuserdata 0x43, lua_gettable
void ScriptContext::scriptHook(lua_State* L, lua_Debug* ar)
{
    if (*static_cast<volatile long*>(&timedOutScripts) > 0)
        getContext(L).onHook(L, ar);
}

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

// 005ab4b0 (registry placeholder func_005ab4b0, 528 B; INFERRED name watchdog): the "ScriptContext Timeout" thread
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

        {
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
}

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

void ScriptContext::startPendingScripts()
{
    if (!scriptsDisabled)
    {
        std::vector<boost::shared_ptr<Script> > copy(pendingScripts);
        pendingScripts.erase(pendingScripts.begin(), pendingScripts.end());
        std::for_each(copy.begin(), copy.end(), boost::bind(&ScriptContext::startScript, this, _1));
    }
}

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
        template<>
        int Bridge<EnumDescriptorItemPtr, false>::on_tostring(const EnumDescriptorItemPtr& object, lua_State* L)
        {
            std::string name = G3D::format("Enum.%s.%s", object->owner.name.c_str(), object->name.c_str());
            lua_pushstring(L, name.c_str());
            return 1;
        }

        template<>
        int Bridge<AllEnumDescriptorsPtr, false>::on_tostring(const AllEnumDescriptorsPtr& object, lua_State* L)
        {
            lua_pushstring(L, "Enums");
            return 1;
        }

        template<>
        int Bridge<EnumDescriptorPtr, false>::on_tostring(const EnumDescriptorPtr& object, lua_State* L)
        {
            lua_pushstring(L, object->name.c_str());
            return 1;
        }

        template class Bridge<G3D::CoordinateFrame, true>;
        template class Bridge<G3D::Vector3, true>;
        template class Bridge<G3D::Color3, true>;
        template class Bridge<BrickColor, true>;
        template class Bridge<boost::shared_ptr<Reflection::DescribedBase>, false>;
        template class Bridge<boost::shared_ptr<Reflection::SignalInstance>, false>;
        template class Bridge<boost::signals::connection, true>;
        template class Bridge<ThreadRef::NodePtr, true>;
        template class Bridge<AllEnumDescriptorsPtr, false>;
        template class Bridge<EnumDescriptorPtr, false>;
        template class Bridge<EnumDescriptorItemPtr, false>;
        template class SingletonBridge<AllEnumDescriptorsPtr>;
        template class SingletonBridge<EnumDescriptorPtr>;
        template class SingletonBridge<EnumDescriptorItemPtr>;
        template class SharedPtrBridge<Reflection::DescribedBase>;
        template class SharedPtrBridge<Reflection::SignalInstance>;
        template bool Bridge<G3D::CoordinateFrame, true>::getValue<Reflection::Value>(lua_State*, size_t, Reflection::Value&);
        template bool Bridge<G3D::Vector3, true>::getValue<Reflection::Value>(lua_State*, size_t, Reflection::Value&);
        template bool Bridge<G3D::Color3, true>::getValue<Reflection::Value>(lua_State*, size_t, Reflection::Value&);
        template bool Bridge<BrickColor, true>::getValue<Reflection::Value>(lua_State*, size_t, Reflection::Value&);
        template bool Bridge<boost::shared_ptr<Reflection::DescribedBase>, false>::getValue<Reflection::Value>(
            lua_State*,
            size_t,
            Reflection::Value&);
        template bool SharedPtrBridge<Reflection::DescribedBase>::getPtr<Reflection::Value>(lua_State*, size_t, Reflection::Value&);
    }
}
