// =============================================================================
// AutoRecover_00551400.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00551400.cpp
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

// INFERRED: callees are only known from disassembly names; types are guesses.
extern "C" int fn_005514a0(int a1);
extern "C" void __fastcall fn_004f0810(void* self, int unusedEdx);
extern "C" void* __fastcall fn_004f0820(void* self, int unusedEdx, void* src);
extern "C" int __fastcall fn_0054bf70(void* self, int unusedEdx);
extern "C" int __fastcall fn_00540e80(void* self, int unusedEdx);
extern "C" void __fastcall fn_00489490(void* self, int unusedEdx, int a, int b, void* c, int d, int e);
extern "C" void __fastcall fn_00502a70(void* self, int unusedEdx);

extern "C" void* __fastcall fn_00551400(void* self, int unusedEdx, void* arg1, void* arg2)
{
    fn_004f0810(self, 0);
    int size = fn_005514a0(8);
    char tmp[4];
    fn_004f0820(tmp, 0, arg2);
    int type = fn_0054bf70(arg1, 0);
    int qty = fn_00540e80(arg1, 0);
    fn_00489490(self, 0, qty, type, *(void**)tmp, size, 0);
    fn_00502a70(&arg2, 0);
    return self;
}
