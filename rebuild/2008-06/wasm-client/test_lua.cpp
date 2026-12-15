#include "lua.h"
#include "lauxlib.h"
#include "lualib.h"
#include <cstdio>
#include <string>

int main()
{
    lua_State* state = luaL_newstate();
    if (!state) return 1;
    if (RobloxExtraSpace::get(state)->getThreadCount() != 1) return 4;
    lua_State* child = lua_newthread(state);
    if (!child || RobloxExtraSpace::get(child)->getThreadCount() != 2) return 5;
    lua_pop(state, 1);
    lua_gc(state, LUA_GCCOLLECT, 0);
    if (RobloxExtraSpace::get(state)->getThreadCount() != 1) return 6;
    luaL_openlibs(state);
    const char* script =
        "local function counter(n) return function() n=n+1 return n end end "
        "local f=counter(40); local t={f(),f()}; "
        "assert(t[1]==41 and t[2]==42); "
        "local ok,err=pcall(function() error('expected') end); "
        "assert(not ok and string.find(err,'expected')); return table.concat(t,',')";
    if (luaL_loadstring(state, script) || lua_pcall(state, 0, 1, 0)) {
        std::fprintf(stderr, "Lua failure: %s\n", lua_tostring(state, -1));
        lua_close(state);
        return 2;
    }
    const char* result = lua_tostring(state, -1);
    bool passed = result && std::string(result) == "41,42";
    lua_close(state);
    if (!passed) return 3;
    std::puts("LUA_514_EXECUTION_PASS");
    return 0;
}
