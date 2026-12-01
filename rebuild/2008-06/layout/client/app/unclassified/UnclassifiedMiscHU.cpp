// =============================================================================
// AutoRecover_0045eef0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0045eef0.cpp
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

// INFERRED: object layout unknown; vtable stores done through byte offsets.
// INFERRED: 8-byte local is {static data ptr 0x5ec170, ctor arg}, copied to self+0x160 on convert failure.

struct Pair8 {
    const void* a;
    int b;
};

extern "C" char vt_0081a154[], vt_0081a144[], vt_0081a13c[], vt_0081a134[], vt_0081a124[];
extern "C" char vt_0081a114[], vt_0081a104[], vt_0081a0f4[], vt_0081a0e4[], vt_0081a0d4[];
extern "C" char vt_00819ce4[];
extern "C" char data_005ec170[];

extern "C" void* __fastcall fn_0045ebe0(void* self, int unusedEdx);
extern "C" bool fn_0060a2f0(Pair8* out);

#define AT(off) (*(const void**)((char*)self + (off)))

extern "C" void* __fastcall fn_0045eef0(void* self, int unusedEdx, int arg)
{
    fn_0045ebe0(self, 0);

    Pair8 v;
    v.a = data_005ec170;
    AT(0x00) = vt_0081a154;
    AT(0x10) = vt_0081a144;
    AT(0x14) = vt_0081a13c;
    AT(0x20) = vt_0081a134;
    AT(0x24) = vt_0081a124;
    AT(0x44) = vt_0081a114;
    AT(0x64) = vt_0081a104;
    AT(0x84) = vt_0081a0f4;
    AT(0xa4) = vt_0081a0e4;
    AT(0xc4) = vt_0081a0d4;
    v.b = arg;
    AT(0x158) = 0;

    if (!fn_0060a2f0(&v)) {
        Pair8* dst = (Pair8*)((char*)self + 0x160);
        if (dst)
            *dst = v;
        AT(0x158) = vt_00819ce4;
        return self;
    }
    AT(0x158) = 0;
    return self;
}
