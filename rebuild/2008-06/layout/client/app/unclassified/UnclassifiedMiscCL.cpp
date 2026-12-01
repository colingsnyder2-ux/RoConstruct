// =============================================================================
// AutoRecover_007f6510.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f6510.cpp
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

// INFERRED: 12-byte by-value accessor, shaped like an MSVC member-function pointer
// for a class with virtual inheritance: {address, this-adjust, vbtable offset}.
struct MemberPtr12 {
    void* fn;
    int adj;
    int vb;
};

extern "C" int __fastcall fn_005da7e0(
    void* self,
    int unusedEdx,
    const char* name,
    const char* category,
    MemberPtr12 a,
    MemberPtr12 b,
    int flags);

extern "C" void fn_005dc090();
extern "C" void fn_005d7500();
extern "C" void fn_007ff3e0();

// INFERRED: global property descriptor object at 0x0097a2d8
extern "C" char g_0097a2d8[];

extern "C" void fn_007f6510()
{
    MemberPtr12 a;
    a.fn = (void*)&fn_005dc090;
    a.adj = -332;
    a.vb = 0;

    MemberPtr12 b;
    b.fn = (void*)&fn_005d7500;
    b.adj = -332;
    b.vb = 0;

    fn_005da7e0(g_0097a2d8, -332, "WalkRotationalVelocity", "Control", b, a, 4);
    atexit((void (__cdecl*)())fn_007ff3e0);
}
