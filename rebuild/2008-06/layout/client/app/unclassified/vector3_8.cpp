// =============================================================================
// AutoRecover_004d9610.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004d9610.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: object layout {void* px; void* pn; sub-object at +8}; arg is a pair of dwords.
struct Pair { int a; int b; };
struct Obj { int px; int pn; };

extern "C" int __fastcall fn_004d8700(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int fn_006a0920(int a1);
extern "C" int __fastcall fn_0041ad40(void* self, int unusedEdx);
extern "C" int __fastcall fn_0041b0f0(void* self, int unusedEdx, void* p);
extern "C" int __fastcall fn_00595840(void* self, int unusedEdx);

extern "C" Obj* __fastcall fn_004d9610(Obj* self, int unusedEdx, Pair* arg)
{
    self->px = 0;
    self->pn = 0;
    fn_004d8700((char*)self + 8, 0, arg->a, arg->b, 0);
    void* d = (void*)fn_006a0920(0x28);
    if (d)
        fn_0041ad40(d, 0);
    fn_0041b0f0(self, 0, d);
    fn_00595840(self, 0);
    return self;
}
