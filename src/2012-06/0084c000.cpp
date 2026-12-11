// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct lua_State;
struct LuaArguments {
    char pad0[0x48];
    int offset;
    lua_State* L;
    bool getBool(int index, bool& value) const;
};

extern "C" int __cdecl lua_gettop(lua_State* L);
extern "C" int __cdecl lua_type(lua_State* L, int idx);
extern "C" int __cdecl lua_toboolean(lua_State* L, int idx);

bool LuaArguments::getBool(int index, bool& value) const {
    index += offset;
    if (index > lua_gettop(L)) {
        return false;
    }
    if (lua_type(L, index) - 1 != 0) {
        return false;
    }
    value = lua_toboolean(L, index) != 0;
    return true;
}