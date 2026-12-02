// =============================================================================
// AutoRecover_007f6570.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f6570.cpp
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

#include <stdlib.h>

// INFERRED: 12-byte by-value descriptor (function pointer, this-adjust, zero), passed on the stack
struct Local_007f6570 {
    void* fn;
    int adj;
    int zero;
};

extern "C" void fn_005dc270();
extern "C" void fn_005d7520();
extern "C" void fn_007ff3c0();
extern "C" char g_0097a26c[];

// INFERRED: the 9 stack arguments are two strings, two 12-byte structs and the int 4
extern "C" int __fastcall fn_005da8b0(void* self, int unusedEdx,
                                      const char* name, const char* group,
                                      Local_007f6570 b, Local_007f6570 a, int flags);

extern "C" void fn_007f6570()
{
    // INFERRED: edx still holds the adjust value (-332) at the call, so it is passed as the dummy edx
    const int adj = -332;

    Local_007f6570 a;
    a.fn = (void*)fn_005dc270;
    a.adj = adj;
    a.zero = 0;

    Local_007f6570 b;
    b.fn = (void*)fn_005d7520;
    b.adj = adj;
    b.zero = 0;

    fn_005da8b0(g_0097a26c, adj, "Jump", "Control", b, a, 4);
    atexit(fn_007ff3c0);
}
