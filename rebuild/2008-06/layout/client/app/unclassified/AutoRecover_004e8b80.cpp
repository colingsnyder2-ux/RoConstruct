// =============================================================================
// AutoRecover_004e8b80.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004e8b80.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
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
