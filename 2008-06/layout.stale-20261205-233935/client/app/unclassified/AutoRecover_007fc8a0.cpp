// =============================================================================
// AutoRecover_007fc8a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007fc8a0.cpp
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

// INFERRED: no class header available; globals modeled as raw externs.
extern "C" void* g_00973d50;
extern "C" const void* g_00973d34;
extern "C" const char g_0080b730[];

// INFERRED: dynamic atexit destructor for Instance::propParent
extern "C" void __cdecl fn_007fc8a0(void)
{
    if (g_00973d50)
        operator delete(g_00973d50);
    g_00973d34 = g_0080b730;
}
