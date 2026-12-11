// =============================================================================
// AutoRecover_0053f340.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0053f340.cpp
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

// INFERRED: all types are opaque; layout of locals guessed from the frame offsets.
extern "C" {
void __fastcall fn_005410b0(void* self, int unusedEdx);
void __fastcall fn_0053f200(void* self, int unusedEdx, int key);
int __fastcall fn_005409e0(void* self, int unusedEdx, void* out, void* key);
int __fastcall fn_005409b0(void* self, int unusedEdx, void* a1);
int __fastcall fn_00540ed0(void* self, int unusedEdx, int a1);
int fn_006a0920(int a1);
int __fastcall fn_00540390(void* self, int unusedEdx);
void __fastcall fn_00540e60(void* self, int unusedEdx, int src);
int __fastcall fn_00540830(void* self, int unusedEdx, void* key, void* val);
int __fastcall fn_00540e40(void* self, int unusedEdx, int a1);
int __fastcall fn_00540370(void* self, int unusedEdx);
int __fastcall fn_00540e80(void* self, int unusedEdx);
int __fastcall fn_00540e90(void* self, int unusedEdx);
void __fastcall fn_00540e20(void* self, int unusedEdx);
int __fastcall fn_0053f720(void* self, int unusedEdx, int a1);

int __fastcall fn_0053f340(char* self, int unusedEdx, int arg)
{
    int set10[3];
    int it18[3];
    int end2c[3];
    int key24[5];

    fn_005410b0(set10, 0);
    fn_0053f200(key24, 0, arg);
    fn_005409e0(self + 8, 0, it18, key24);
    int endIt = fn_005409b0(self + 8, 0, end2c);
    if ((unsigned char)fn_00540ed0(it18, 0, endIt)) {
        int mem = fn_006a0920(0x24);
        int made = mem ? fn_00540390((void*)mem, 0) : 0;
        fn_00540e60(set10, 0, made);
        int slot = fn_00540830(self + 8, 0, key24, set10);
        fn_00540e40((void*)slot, 0, 0);
    } else {
        int p = fn_00540e90(it18, 0);
        fn_00540e40(set10, 0, p + 0xc);
    }
    fn_00540370(key24, 0);
    int q = fn_00540e80(set10, 0);
    int r = fn_0053f720((void*)q, 0, arg);
    fn_00540e20(set10, 0);
    return r;
}
}
