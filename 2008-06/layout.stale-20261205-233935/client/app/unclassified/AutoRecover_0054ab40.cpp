// =============================================================================
// AutoRecover_0054ab40.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0054ab40.cpp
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

namespace boost
{
    // ?call_once@boost@@YAXP6AXXZAAJ@Z
    void call_once(void (*func)(), long& flag);
}

// INFERRED: one-time init routine at 0x54ab60
extern "C" void fn_0054ab60();

// INFERRED: once-flag guarding the init
extern "C" long g_00973984;

// INFERRED: singleton pointer filled in by the init routine
extern "C" void* g_0097db44;

#pragma optimize("", off)

// INFERRED: singleton-style accessor: run one-time init guarded by the flag,
// then return the stored pointer.
extern "C" void* fn_0054ab40()
{
    boost::call_once(fn_0054ab60, g_00973984);
    return g_0097db44;
}
