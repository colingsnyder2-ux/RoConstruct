// =============================================================================
// ClrMisc_005183a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/ClrMisc_005183a0.cpp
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

namespace G3D { class Color3 { public: float r, g, b; unsigned int hashCode() const; }; unsigned int Color3::hashCode() const { return *(unsigned int*)&r + 0x25u * *(unsigned int*)&g + 0x65u * *(unsigned int*)&b; } }
namespace Wml { class MTVertex { public: int m_pad; int m_iLabel; int GetLabel() const; }; int MTVertex::GetLabel() const { return m_iLabel; } }
struct TValue { double n; int tt; };
struct lua_State { char pad[8]; TValue* top; };
void lua_pushnumber(lua_State* L, double n) { L->top->n = n; L->top->tt = 3; L->top = (TValue*)((char*)L->top + 16); }
