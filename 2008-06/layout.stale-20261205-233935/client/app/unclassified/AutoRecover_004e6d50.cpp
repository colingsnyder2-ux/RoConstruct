// =============================================================================
// AutoRecover_004e6d50.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004e6d50.cpp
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

#include <new>

extern "C" int __fastcall fn_004e6050(void* self, int unusedEdx, int a1);

// INFERRED: element type with non-trivial ctor/dtor (0x4f0810 / 0x502a70 in the original)
struct Elem4 {
    float v;
    __declspec(noinline) Elem4() {}
    __declspec(noinline) ~Elem4() {}
};

// INFERRED: 4-element array passed by value as args 4..7 (destroyed at function end)
struct Quad4 {
    Elem4 e[4];
};

// INFERRED: object layout from the member accesses in the disassembly
struct Fn004e6d50Obj {
    int   field0;
    float x, y, z;
    Quad4 quad;      // +0x10
    int   field20;
};

extern "C" Fn004e6d50Obj* __fastcall fn_004e6d50(Fn004e6d50Obj* self, int unusedEdx,
                                                 float x, float y, float z,
                                                 Quad4 q,
                                                 int a8, int a9)
{
    self->x = 0.0f;
    self->y = 0.0f;
    self->z = 0.0f;
    new (&self->quad) Quad4();
    self->x = x;
    self->y = y;
    self->z = z;
    fn_004e6050(&self->quad, 0, (int)&q);
    self->field0  = a8;
    self->field20 = a9;
    return self;
}
