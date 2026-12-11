// =============================================================================
// Quadric__AutoRecover_00685e10.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/rbxogre/Quadric__AutoRecover_00685e10.cpp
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

// INFERRED: class unknown; copies a 3-float vector into self+0x20.
struct Vec3f { float x, y, z; };

struct Fn685e10Self {
    char pad[0x20];
    float x, y, z;
};

extern "C" void __fastcall fn_00685e10(Fn685e10Self* self, int unusedEdx, const Vec3f* v)
{
    self->x = v->x;
    self->y = v->y;
    self->z = v->z;
}
