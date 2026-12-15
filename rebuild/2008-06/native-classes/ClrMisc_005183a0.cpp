// EXACT (nc_build 100.00 each): Color3::hashCode (005183a0), Wml::MTVertex::GetLabel (0054bf70, unoptimized ebp frame via pragma optimize off), lua_pushnumber (00612200).
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
namespace G3D { class Color3 { public: float r, g, b; unsigned int hashCode() const; }; unsigned int Color3::hashCode() const { return *(unsigned int*)&r + 0x25u * *(unsigned int*)&g + 0x65u * *(unsigned int*)&b; } }
#pragma optimize("", off) // target 0054bf70 is an unoptimized ebp frame (push ebp; mov [ebp-4],ecx; mov eax,[ebp-4]; mov eax,[eax+4])
namespace Wml { class MTVertex { public: int m_pad; int m_iLabel; int GetLabel() const; }; int MTVertex::GetLabel() const { return m_iLabel; } }
#pragma optimize("", on)
struct TValue { double n; int tt; };
struct lua_State { char pad[8]; TValue* top; };
void lua_pushnumber(lua_State* L, double n) { L->top->n = n; L->top->tt = 3; L->top = (TValue*)((char*)L->top + 16); }
