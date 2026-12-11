// =============================================================================
// AutoRecover_0055d670.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0055d670.cpp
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

extern "C" char g_00944328[];   // INFERRED: unnamed global at 0x00944328 in the original
// INFERRED: the disassembly pushes four stack args and the caller pops them (add esp, 0x10), so the helper is plain cdecl here.
extern "C" void __cdecl fn_0055cfa0(int a1, int a2, int a3, int a4);

// INFERRED: signature (a, b, c), cdecl
extern "C" void __cdecl fn_0055d670(int a, int b, int c)
{
    if (c != 3)
    {
        char zero = 0;
        fn_0055cfa0(a, b, c, *(int*)&zero);
        return;
    }
    // INFERRED: ((int)&g_00944328) is an address in the original, written as a plain immediate.
    *(int*)b = ((int)&g_00944328);
}
