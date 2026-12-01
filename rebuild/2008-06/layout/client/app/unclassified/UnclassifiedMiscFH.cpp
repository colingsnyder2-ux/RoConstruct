// =============================================================================
// AutoRecover_007fe5c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007fe5c0.cpp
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

// INFERRED: prop_SoundEnabled is a file-local static whose destructor resets the vtable
// and frees a heap pointer at +0x18. The real class is unknown, so declare the globals
// as externs and the base vtable as an unknown global.
extern "C" void* g_00977730;
extern "C" void* g_00977718;
extern "C" char g_0080b730[]; // INFERRED: vtable of the base class, address taken only

extern "C" void fn_007fe5c0(void)
{
    if (g_00977730)
        operator delete(g_00977730);
    g_00977718 = (void*)g_0080b730; // INFERRED: base vtable pointer reset
}
