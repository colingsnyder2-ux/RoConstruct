// =============================================================================
// AutoRecover_00540780.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00540780.cpp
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

// INFERRED: the 8-byte values are small pair structs (e.g. points/sizes), copied as two dwords.
struct Pair8 {
    int a;
    int b;
};

extern "C" Pair8* __fastcall fn_00540660(void* self, int unusedEdx, void* a1);
extern "C" Pair8* __fastcall fn_00540630(void* self, int unusedEdx, void* a1);
extern "C" int __fastcall fn_00541400(void* self, int unusedEdx, void* a1, int a2, int a3, int a4, int a5);

extern "C" int __fastcall fn_00540780(void* self, int unusedEdx)
{
    Pair8 tmp1;
    Pair8 tmp2;
    Pair8 out;

    Pair8 first = *fn_00540660(self, 0, &tmp1);
    Pair8 second = *fn_00540630(self, 0, &tmp2);

    return fn_00541400(self, 0, &out, second.a, second.b, first.a, first.b);
}
