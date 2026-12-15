// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// W5: 00612220 lua_pushinteger (lapi.c, Lua 5.1 compiled as C++ in the exe: C++ mangling). Layout mirrors lua 5.1.1 lua_State/TValue.
struct lua_State;
struct TValueW5 { double n; int tt; };   // 16 B via 8-byte alignment
struct lua_StateW5 { char pad[8]; TValueW5* top; };
void lua_pushinteger(lua_State* L, int n) {
	lua_StateW5* S = (lua_StateW5*)L;
	TValueW5* o = S->top;    // setnvalue(L->top, n)
	o->n = (double)n;
	o->tt = 3;               // LUA_TNUMBER
	S->top++;                // api_incr_top
}
