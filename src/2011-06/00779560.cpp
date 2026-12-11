// from server: 100% by lenkuti
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /GS- /MD
struct lua_State;
extern "C" void lua_pushlstring(lua_State*, const char*, unsigned);

int pushWeakThreadRefName(void*, lua_State* state) {
    lua_pushlstring(state, "WeakThreadRef", sizeof("WeakThreadRef") - 1);
    return 1;
}

