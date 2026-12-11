// =============================================================================
// W5_luapush.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/W5_luapush.cpp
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
