// =============================================================================
// AutoRecover_007f65d0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f65d0.cpp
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

extern "C" void fn_005dc2f0();
extern "C" void fn_005d7550();
extern "C" void fn_007ff3a0();

// INFERRED: 12-byte by-value record {function, adjustor, 0} (member-pointer-like).
struct MemberFnRec {
    void* fn;
    int adj;
    int zero;
};

extern "C" int __fastcall fn_005da640(void* self, int unusedEdx,
                                      const char* a1, const char* a2,
                                      MemberFnRec a3, MemberFnRec a4, int a5);

// INFERRED: global object constructed at 0x0097a4b0 (static property descriptor)
extern char g_0097a4b0[];

extern "C" void fn_007f65d0()
{
    MemberFnRec getter;
    getter.fn = (void*)&fn_005dc2f0;
    getter.adj = -332;
    getter.zero = 0;

    MemberFnRec setter;
    setter.fn = (void*)&fn_005d7550;
    setter.adj = -332;
    setter.zero = 0;

    // INFERRED: edx is left holding -332 by the original (thiscall); reuse it as the dummy.
    fn_005da640(g_0097a4b0, -332, "TargetPoint", "Control", setter, getter, 4);
    atexit((void (__cdecl *)())fn_007ff3a0);
}
