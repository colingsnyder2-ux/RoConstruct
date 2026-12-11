// =============================================================================
// AutoRecover_004ea860.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004ea860.cpp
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

// INFERRED: no class header was available, so the object layout and types below are guesses.
// INFERRED: the unwind funclets (EH states 0..2) are not reproduced; the body is written straight-line.

struct fn_004ea860_Self {
    void* px;          // +0  shared_ptr<data_t>::px
    void* pn;          // +4  shared_ptr<data_t>::pn
    char  member8[1];  // +8  sub-object constructed by fn_004ea260
};

struct fn_004ea860_Arg {
    int a;   // +0
    int b;   // +4
};

extern "C" int  __fastcall fn_004ea260(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int  fn_006a0920(int a1);
extern "C" int  __fastcall fn_0041ad40(void* self, int unusedEdx);               // data_t::data_t()
extern "C" int  __fastcall fn_0041b0f0(void* self, int unusedEdx, void* p);      // shared_ptr::reset(data_t*)
extern "C" int  __fastcall fn_00595840(void* self, int unusedEdx);

extern "C" fn_004ea860_Self* __fastcall fn_004ea860(fn_004ea860_Self* self, int unusedEdx, fn_004ea860_Arg* arg)
{
    self->px = 0;
    self->pn = 0;
    fn_004ea260(&self->member8, 0, arg->a, arg->b, 0);

    void* mem = (void*)fn_006a0920(0x28);
    void* data = 0;
    if (mem) {
        fn_0041ad40(mem, 0);
        data = mem;
    }
    fn_0041b0f0(self, 0, data);
    fn_00595840(self, 0);
    return self;
}
