// =============================================================================
// AutoRecover_004e9020.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004e9020.cpp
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

struct Slot { int a; int b; int c; };
extern "C" void* __stdcall fn_005875e0(void* desc);
extern "C" int __fastcall fn_004e8e70(void* self, int unusedEdx, void* a1, void* a2, void* a3, int a4);

// INFERRED: 5875e0 takes one stack arg (no ecx set); remaining 4 pushes feed 4e8e70.
extern "C" Slot* __fastcall fn_004e9020(void* self, int unusedEdx, Slot* out, void* desc, void* a3, void* a4)
{
    volatile int zero = 0;
    (void)zero;
    if (desc) {
        void* sig = fn_005875e0(desc);
        fn_004e8e70((char*)sig + 0x10, 0, out, &a4, a3, 0);
        return out;
    }
    out->b = 0;
    out->c = 0;
    *((char*)out + 0xc) = 0;
    return out;
}
