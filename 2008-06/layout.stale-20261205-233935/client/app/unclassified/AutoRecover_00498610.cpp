// =============================================================================
// AutoRecover_00498610.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00498610.cpp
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

// INFERRED: layouts from disassembly only; G3D Array<Vector4> is 3 dwords with data pointer first.
extern "C" void __fastcall fn_00507d20_unused();
namespace G3D { struct System { static void alignedFree(void* p); }; }

struct Vec4Array {
    void* data;
    int   a;
    int   b;
    ~Vec4Array() { G3D::System::alignedFree(data); }
};

extern "C" void __fastcall fn_00496ef0(Vec4Array* self, int unusedEdx, const Vec4Array* src);

struct Obj498610 {
    int       id;
    Vec4Array arr;
    bool      f1;
    bool      f2;
};

extern "C" Obj498610* __fastcall fn_00498610(Obj498610* self, int unusedEdx, int id,
                                             int unusedArg2, Vec4Array src,
                                             bool f1, bool f2)
{
    self->id = id;
    fn_00496ef0(&self->arr, 0, &src);
    self->f1 = f1;
    self->f2 = f2;
    return self;
}
