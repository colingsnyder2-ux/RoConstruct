// =============================================================================
// AutoRecover_00540830.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00540830.cpp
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

// INFERRED: types are guesses from the disassembly. The names in the callee comments are mislabeled symbols.
struct Iter { int a; int b; };
struct Holder { int v; };

extern "C" int __fastcall fn_00541c70(void* self, int unusedEdx, Iter* out, int key);
extern "C" int __fastcall fn_005409b0(void* self, int unusedEdx, Iter* out);
extern "C" int __fastcall fn_00540ed0(void* self, int unusedEdx, int a1);
extern "C" int fn_0054c610(int a1);
extern "C" int __fastcall fn_00542680(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_005411e0(void* self, int unusedEdx);
extern "C" int __fastcall fn_00541d70(void* self, int unusedEdx, int key, int val);
extern "C" int __fastcall fn_005410b0(void* self, int unusedEdx);
extern "C" int __fastcall fn_00540e20(void* self, int unusedEdx);
extern "C" Iter* __fastcall fn_00541650(void* self, int unusedEdx, Iter* out, int a, int b, int c);
extern "C" int __fastcall fn_00541e00(void* self, int unusedEdx, int key);
extern "C" int __fastcall fn_0054bf70(void* self, int unusedEdx);
extern "C" int __fastcall fn_00542640(void* self, int unusedEdx);

extern "C" void __fastcall fn_00540830(char* self, int unusedEdx, int key)
{
    Iter it;
    Iter tmp;
    Holder h;
    Holder g;
    fn_00541c70(self, 0, &it, key);
    if (!(fn_00540ed0(&it, 0, fn_005409b0(self, 0, &tmp)) & 0xff)) {
        int t = fn_0054c610(fn_0054bf70(&it, 0));
        if (!(fn_00541d70(self + 8, 0, key, t) & 0xff))
            goto done;
    }
    {
        Iter saved = it;
        int r1 = fn_005410b0(&h, 0);
        int r2 = fn_00542680(&g, 0, key, r1);
        Iter* res = fn_00541650(self, 0, &tmp, saved.a, saved.b, r2);
        it = *res;
        fn_005411e0(&g, 0);
        fn_00540e20(&h, 0);
    }
done:
    fn_00542640(&it, 0);
}
