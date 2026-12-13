// =============================================================================
// AutoRecover_0048b8a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0048b8a0.cpp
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

// INFERRED: signature from the disassembly (thiscall, 3 stack args, ret 0xc); the arg types are guesses.
#include <new>
#include <G3D/Vector2.h>
#include <G3D/Vector2int16.h>
struct Vec2 { float x, y; };
struct Vec2i16 { short x, y; };

// INFERRED: callee at +0xc in the vtable of the object at [arg+0x18]; takes (ptr, Vector2int16*).
struct Target { virtual void v0(); virtual void v1(); virtual void v2(); virtual void set(void* sub, Vec2i16* v); };
struct Holder { char pad[0x18]; Target* target; };

// G3D::Vector2int16::Vector2int16(const Vector2&)

extern "C" void __fastcall fn_0048b8a0(char* self, int unusedEdx, const Vec2* pair, Holder* a, Holder* b)
{
    Vec2i16 v;
    ::new (&v) G3D::Vector2int16(*(const G3D::Vector2*)(pair));
    a->target->set(self ? self + 0x14 : 0, &v);

    Vec2i16 w;
    ::new (&w) G3D::Vector2int16(*(const G3D::Vector2*)(pair + 1));
    b->target->set(self ? self + 0x14 : 0, &w);
}
