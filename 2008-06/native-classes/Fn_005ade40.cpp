// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// hand-written: 005ade40 ScriptContext::loadfile as its own unit (body from ScriptFileLoad.cpp)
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
}
