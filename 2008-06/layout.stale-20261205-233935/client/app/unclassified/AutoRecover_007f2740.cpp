// =============================================================================
// AutoRecover_007f2740.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f2740.cpp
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

#pragma optimize("g", off)

namespace G3D
{
struct VAR { VAR(); char pad[1]; };
}

// INFERRED: global static VAR object constructed at startup, destructor registered via atexit
G3D::VAR g_00973940;
extern "C" void fn_007fc690(void);
extern "C" int __cdecl atexit(void (__cdecl *f)(void));

extern "C" void fn_007f2740(void)
{
    g_00973940.VAR::VAR();
    atexit(fn_007fc690);
}
