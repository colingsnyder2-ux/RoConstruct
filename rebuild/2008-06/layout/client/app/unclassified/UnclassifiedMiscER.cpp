// =============================================================================
// AutoRecover_00541e20.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00541e20.cpp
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

// INFERRED: std::set<int>::erase(first, last) with 8-byte iterators; begin/end/clear/==/!=/++/erase/_Make_iter are extern helpers.
struct It8 { int a, b; };

extern "C" It8* __fastcall fn_0054f140(void* self, int unusedEdx, It8* ret);
extern "C" int __fastcall fn_00540ed0(void* self, int unusedEdx, It8* a1);
extern "C" int __fastcall fn_005409b0(void* self, int unusedEdx, It8* a1);
extern "C" int __fastcall fn_00540d60(void* self, int unusedEdx);
extern "C" bool __fastcall fn_00540f20(void* self, int unusedEdx, It8* a1);
extern "C" It8* __fastcall fn_00544570(void* self, int unusedEdx, It8* ret, int a2);
extern "C" int __fastcall fn_00543670(void* self, int unusedEdx, It8* ret, int a, int b);
extern "C" It8* __fastcall fn_00544730(void* self, int unusedEdx, It8* ret, int a, int b);

extern "C" It8* __fastcall fn_00541e20(void* self, int unusedEdx, It8* ret, It8 first, It8 last)
{
    It8 t8, t10, t18, t20;
    if ((unsigned char)fn_00540ed0(&first, 0, fn_0054f140(self, 0, &t8))
        && (unsigned char)fn_00540ed0(&last, 0, (It8*)fn_005409b0(self, 0, &t10)))
    {
        fn_00540d60(self, 0);
        fn_0054f140(self, 0, ret);
        return ret;
    }
    while ((unsigned char)fn_00540f20(&first, 0, &last)) {
        It8* p = fn_00544570(&first, 0, &t18, 0);
        fn_00543670(self, 0, &t20, p->a, p->b);
    }
    fn_00544730(self, 0, ret, first.a, first.b);
    return ret;
}
