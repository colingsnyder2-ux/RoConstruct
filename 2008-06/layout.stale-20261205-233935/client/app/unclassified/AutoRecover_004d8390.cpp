// =============================================================================
// AutoRecover_004d8390.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004d8390.cpp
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

struct SlotResult {
    int a0;
    int a4;
    int a8;
    char ac;
};

extern "C" void* __stdcall fn_005875e0(void* desc);
extern "C" int __fastcall fn_004d81c0(void* self, int unusedEdx, SlotResult* out, int* a2, int a3, int a4);

// INFERRED: arg1 is a hidden return struct, arg2 a signal desc pointer; ecx is unused.
extern "C" SlotResult* __fastcall fn_004d8390(void* self, int unusedEdx, SlotResult* out, void* desc, int a3, int a4)
{
    if (desc) {
        void* sig = fn_005875e0(desc);
        fn_004d81c0((char*)sig + 0x10, 0, out, &a4, a3, 0);
        return out;
    }
    out->a4 = 0;
    out->a8 = 0;
    out->ac = 0;
    return out;
}
