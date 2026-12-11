// =============================================================================
// AutoRecover_007f64b0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f64b0.cpp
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

// INFERRED: Three-word values represent member function pointers.
struct MemberFunction {
    void (__cdecl *function)();
    int adjustment;
    int virtualBase;
};

extern "C" char g_0097a4e8;
extern "C" void __cdecl fn_005d74d0();
extern "C" void __cdecl fn_005dbf80();
extern "C" void __cdecl fn_007ff400();

extern "C" int __fastcall fn_005da710(
    void* self, int unusedEdx, const char* name, const char* category,
    MemberFunction getter, MemberFunction setter, int flags);

extern "C" void __cdecl fn_007f64b0()
{
    MemberFunction getter = { fn_005d74d0, -332, 0 };
    MemberFunction setter = { fn_005dbf80, -332, 0 };
    fn_005da710(&g_0097a4e8, -332, "WalkDirection", "Control", setter, getter, 4);
    atexit(fn_007ff400);
}
