// =============================================================================
// AutoRecover_007f2720.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f2720.cpp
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

// INFERRED: Member declaration aliases the native VAR constructor.
namespace G3D
{
struct VARCtor {
    void construct();
};
}

#pragma comment(linker, "/alternatename:?construct@VARCtor@G3D@@QAEXXZ=??0VAR@G3D@@QAE@XZ")

extern "C" G3D::VARCtor g_009738d0;
extern "C" void __cdecl fn_007fc680();
extern "C" int __cdecl atexit(void (__cdecl*)());

extern "C" void __cdecl fn_007f2720()
{
    g_009738d0.construct();
    atexit(fn_007fc680);
}
