// =============================================================================
// AutoRecover_004e8ac0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/AutoRecover_004e8ac0.cpp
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

extern "C" int __fastcall fn_004d7e30(void* self, int unusedEdx);
extern "C" int __fastcall fn_004e7880(void* self, int unusedEdx, void* a1);
namespace G3D { class System { // INFERRED: exe ?alignedMalloc@System@G3D@@SAPAXII@Z: System is a class with static members
public:
static void* alignedMalloc(unsigned, unsigned);
static void memset(void*, unsigned char, unsigned);
}; }

// INFERRED: 4-dword array object (vtable, size, data, capacity), passed by value
struct Arr {
    void** vt; int size; void* data; int cap;
    ~Arr() { fn_004d7e30(this, 0); }
};
extern void* g_arrVt[]; // INFERRED: vtable at 0x826c04

struct Obj {
    int a; int b; Arr arr; int c;
};

extern "C" Obj* __fastcall fn_004e8ac0(Obj* self, int unusedEdx, int a1, Arr src, int a6, int a7)
{
    self->b = 0;
    self->arr.vt = g_arrVt;
    self->arr.cap = 10;
    self->arr.size = 0;
    self->arr.data = G3D::System::alignedMalloc(0x28, 0x10);
    G3D::System::memset(self->arr.data, 0, self->arr.cap * 4);
    self->b = a1;
    if (&self->arr != &src) {
        fn_004d7e30(&self->arr, 0);
        fn_004e7880(&self->arr, 0, &src);
    }
    self->a = a6;
    self->c = a7;
    return self;
}
