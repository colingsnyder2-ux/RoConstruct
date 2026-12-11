// =============================================================================
// AutoRecover_004e8b80.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/AutoRecover_004e8b80.cpp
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

// INFERRED: object = {int a; int b; Table t (vptr,count,data,cap); int c}; ctor takes a Table by value (4 dwords) + 3 ints.
extern "C" int __fastcall fn_004d7e30(void* self, int unusedEdx);
extern "C" int __fastcall fn_004e7880(void* self, int unusedEdx, int a1);

namespace G3D { struct System { static void* alignedMalloc(unsigned size, unsigned align); static void memset(void* p, unsigned char v, unsigned n); }; }

struct Table {
    virtual ~Table() {}
    int count;
    void* data;
    int cap;
};

struct Obj {
    int a;
    int b;
    Table t;
    int c;
    Obj(Table src, int x, int y, int z, int w);
};

Obj::Obj(Table src, int x, int y, int z, int w)
{
    b = 0;
    t.count = 0;
    t.cap = 10;
    t.data = G3D::System::alignedMalloc(0x28, 0x10);
    G3D::System::memset(t.data, 0, t.cap * 4);
    b = src.count;
    if (&t != &src) {
        fn_004d7e30(&t, 0);
        fn_004e7880(&t, 0, (int)&src);
    }
    a = z;
    c = w;
}
