// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// NOT BYTE-EXACT 102 vs 100: target has no `push ecx` (the 5122d0 ctor result lives in a pointer-sized slot that is the Holder-like handle, not a Vector2int16); 0048b8a0 needs the real handle type.
// 0048b8a0: thiscall, 3 stack args (ret 0xc). INFERRED: types from the disassembly only; callee 005122d0 is
// G3D::Vector2int16::Vector2int16(const Vector2&) (fastcall stand-in), vtable slot +0xc of the object at [arg+0x18].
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
