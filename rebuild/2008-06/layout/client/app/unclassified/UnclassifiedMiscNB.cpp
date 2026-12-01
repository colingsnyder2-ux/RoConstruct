// =============================================================================
// AutoRecover_005a9e00.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005a9e00.cpp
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

extern "C" int fn_006115b0(int a1, int a2, int a3);
extern "C" int fn_00612280(int a1, int a2);

// INFERRED: global at 0x95b1d4 holds a type-name pointer; string at 0x834370 is 'Enums'
extern int g_0095b1d4;
extern const char g_00834370[];

extern "C" int __cdecl fn_005a9e00(int state)
{
    fn_006115b0(state, 1, g_0095b1d4);
    fn_00612280(state, (int)g_00834370);
    return 1;
}
