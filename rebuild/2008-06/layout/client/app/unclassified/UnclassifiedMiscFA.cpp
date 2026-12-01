// =============================================================================
// AutoRecover_0053f580.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0053f580.cpp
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

// INFERRED: layout and helper signatures taken from the disassembly only; not compiled or diffed.
extern "C" int __fastcall fn_00540fb0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00540ce0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00402410(void* self, int unusedEdx);
extern "C" int __fastcall fn_005410d0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_005400f0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_0053f470(void* self, int unusedEdx, int a1);
extern "C" void __fastcall fn_00541030(void* self);
extern "C" int __fastcall fn_0071f210(int self, int unusedEdx, void* out);
extern "C" void __fastcall fn_004e6c00(int self);
extern "C" void __fastcall fn_004d8320(void* self, int unusedEdx, int a1);
extern "C" void __fastcall fn_00502a70(void* self);

struct Tmp8 { int a, b; };

extern "C" void __fastcall fn_0053f580(char* self, int unusedEdx, int arg)
{
    {
        Tmp8 t;
        fn_00540fb0(&t, 0, arg);
        fn_00540ce0(self + 0x28, 0, (int)&t);
        fn_00541030(&t);
    }
    {
        Tmp8 t;
        fn_00540fb0(&t, 0, arg);
        fn_00540ce0(self + 0x48, 0, (int)&t);
        fn_00541030(&t);
    }
    int ptr[4];
    int r = fn_0071f210(arg, 0, ptr);
    fn_004e6c00(r + 0x20);
    if ((unsigned char)fn_00402410(ptr, 0)) {
        int tmp;
        int copy = fn_005410d0(&tmp, 0, (int)ptr);
        fn_005400f0(self, 0, copy);
        fn_004d8320(self, 0, arg);
    } else {
        fn_004d8320(self, 0, arg);
    }
    fn_0053f470(self, 0, arg);
    fn_00502a70(ptr);
}
