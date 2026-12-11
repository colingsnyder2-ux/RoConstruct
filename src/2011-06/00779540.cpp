// from server: 100% by lenkuti
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /GS- /MD
struct lua_State;
extern "C" void lua_pushlstring(lua_State*, const char*, unsigned);

int pushConnectionName(void*, lua_State* state) {
    lua_pushlstring(state, "Connection", sizeof("Connection") - 1);
    return 1;
}
