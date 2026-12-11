// =============================================================================
// Vector2int16__L4_Draw0048b8a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/Vector2int16__L4_Draw0048b8a0.cpp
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

// 0048b8a0: thiscall, 3 stack args (ret 0xc). INFERRED: types from the disassembly only; callee 005122d0 is
namespace RBX { class Rect { public: float x0, y0, x1, y1; }; }
struct Vec2 { float x, y; };
#include <new>
struct Vec2; struct Vec2i16 { short x, y; Vec2i16(const Vec2& v); };
struct Target { virtual void v0(); virtual void v1(); virtual void v2(); virtual void set(void* sub, Vec2i16* v); };
struct Holder { char pad[0x18]; Target* target; };
struct S {
	void draw(const RBX::Rect* pair, const void* a, const void* b);
};
void S::draw(const RBX::Rect* pair, const void* a, const void* b)
{
	Vec2i16 v(*(const Vec2*)pair);
	((const Holder*)a)->target->set(this ? (char*)this + 0x14 : 0, &v);
	Vec2i16 w(*((const Vec2*)pair + 1));
	((const Holder*)b)->target->set(this ? (char*)this + 0x14 : 0, &w);
}
