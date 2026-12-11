// =============================================================================
// AutoRecover_004e8a00.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004e8a00.cpp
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

#include <stddef.h>

namespace G3D
{
class System {
public:
    static void* alignedMalloc(unsigned int bytes, unsigned int alignment);
    static void memset(void* dst, unsigned char value, unsigned int n);
};
}

extern "C" int __fastcall fn_004d7e30(void* self, int unusedEdx);
extern "C" int __fastcall fn_004e7880(void* self, int unusedEdx, int a1);

// INFERRED: the unknown global at 0x826bfc is the vtable of the array-like sub-object.
extern "C" char g_00826bfc[];

// INFERRED: the 16-byte by-value argument (args 2..5) is a small array-like
// object with a vtable pointer, a count, a data pointer and a capacity.
struct SubArr {
    void* vtbl;
    int count;
    void* data;
    int capacity;

    // INFERRED: destructor resets the vtable and releases storage via fn_004d7e30.
    ~SubArr()
    {
        vtbl = (void*)g_00826bfc;
        fn_004d7e30(this, 0);
    }
};

// INFERRED: owner object layout from the offsets used in the constructor.
struct Owner {
    int v0;           // +0x00
    int v4;           // +0x04
    SubArr arr;       // +0x08 .. +0x17
    int v18;          // +0x18
};

extern "C" Owner* __fastcall fn_004e8a00(Owner* self, int unusedEdx,
                                         int arg1, SubArr src,
                                         int arg6, int arg7)
{
    self->v4 = 0;
    self->arr.vtbl = (void*)g_00826bfc;
    self->arr.capacity = 10;
    self->arr.count = 0;
    self->arr.data = G3D::System::alignedMalloc(0x28, 0x10);
    G3D::System::memset(self->arr.data, 0, self->arr.capacity * 4);
    self->v4 = arg1;
    if (&self->arr != &src) {
        fn_004d7e30(&self->arr, 0);
        fn_004e7880(&self->arr, 0, (int)&src);
    }
    self->v0 = arg6;
    self->v18 = arg7;
    return self;
}
