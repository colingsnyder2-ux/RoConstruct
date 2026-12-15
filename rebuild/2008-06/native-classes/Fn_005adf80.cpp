// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// hand-written: 005adf80 ScriptContext::dofile as its own unit (body from ScriptFileLoad.cpp)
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

// dsw 12-13: inline (select-any COMDAT) like the other ScriptContext units' copies; 005a86e0 is a single folded copy.
inline ScriptContext& ScriptContext::getContext(lua_State* thread)
{
    lua_pushlightuserdata(thread, RBX_LUA_GLOBAL_SCRIPTCONTEXT);
    lua_gettable(thread, LUA_GLOBALSINDEX);
    ScriptContext* context = static_cast<ScriptContext*>(lua_touserdata(thread, -1));
    lua_pop(thread, 1);
    return *context;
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
}
