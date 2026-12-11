// =============================================================================
// AutoRecover_005a1380.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005a1380.cpp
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

// INFERRED: the disassembly pushes four stack args and the caller pops them
// (add esp,0x10), with no ecx setup, so the callee is declared cdecl here,
// as in the verified analog, rather than as the fastcall helper form.
extern "C" void __cdecl fn_005a0400(int a1, int a2, int a3, int a4);

// INFERRED: the value stored at 0x94ba80 is the address of an unknown global
// (probably a vtable), so it is declared as an extern symbol.
extern "C" char g_0094ba80[];

extern "C" void __cdecl fn_005a1380(int a, int b, int c)
{
    if (c != 3)
    {
        char zero = 0;
        fn_005a0400(a, b, c, *(int*)&zero);
        return;
    }
    *(int*)b = (int)g_0094ba80;
}
