// =============================================================================
// AutoRecover_004ea490.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004ea490.cpp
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

// INFERRED: the object is a boost::signals slot-like wrapper: [0]/[4] hold a
// shared_ptr<data_t>, and the 16-byte functor lives at +8.

struct Func16 {
    int a, b, c, d;
};

struct SlotObj {
    void* px;          // shared_ptr<data_t>::px
    void* pn;          // shared_ptr<data_t>::pn
    int   functor[4];  // function object at +8
};

extern "C" int  __fastcall fn_004e9fa0(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5);
extern "C" int  fn_006a0920(int a1);
extern "C" int  __fastcall fn_00595840(void* self, int unusedEdx);
// data_t::data_t()
extern "C" void* __fastcall fn_0041ad40(void* self, int unusedEdx);
// shared_ptr<data_t>::reset(data_t*)
extern "C" void  __fastcall fn_0041b0f0(void* self, int unusedEdx, void* p);

extern "C" SlotObj* __fastcall fn_004ea490(SlotObj* self, int unusedEdx, const Func16* arg)
{
    self->px = 0;
    self->pn = 0;

    Func16 f = *arg;
    fn_004e9fa0(&self->functor[0], 0, f.a, f.b, f.c, f.d, 0);

    void* mem = (void*)fn_006a0920(0x28);
    void* data = 0;
    if (mem)
        data = fn_0041ad40(mem, 0);
    fn_0041b0f0(self, 0, data);

    fn_00595840(self, 0);
    return self;
}
