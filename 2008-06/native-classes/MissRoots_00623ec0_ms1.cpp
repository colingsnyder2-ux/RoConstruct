// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// NOT BYTE-EXACT 76 B vs 128 B target (ms1): reset<int> and the 4 B new are inlined here, the target keeps 0x612de0 as an out-of-line call and a null-checked CRT new; /Ob0|/Ob1|nothrow|ref() spellings no better.
// 00623ec0 (called from lua_newstate-like 00623f40): constructs a {boost::shared_ptr<int>, bool} header 12 bytes before
// the lua_State (this = L - 0xc, null-checked): both members zeroed, then ptr.reset(new int(1)) (0x612de0 is the ICF-merged
// shared_ptr<T>::reset<T>(T*), registry names it slot_base::data_t; the allocation is 4 bytes holding 1).
// INFERRED: struct name/layout and that it is the Roblox luai_userstateopen hook (registry label rbx_userstateopen, unverified).
#include <new>
#include <boost/shared_ptr.hpp>
struct lua_State;
struct LuaStateHeader {
    boost::shared_ptr<int> ref;
    bool flag;
    LuaStateHeader() : flag(false) { ref.reset(new int(1)); }
};
void __cdecl rbx_userstateopen(lua_State* L)
{
    LuaStateHeader* h = L ? (LuaStateHeader*)((char*)L - 12) : 0;
    new (h) LuaStateHeader;
}
