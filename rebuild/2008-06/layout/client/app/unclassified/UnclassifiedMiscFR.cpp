// =============================================================================
// AutoRecover_007f6450.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f6450.cpp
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

// INFERRED: Three-word values represent member-function pointers.
struct MemberPointer {
    void (*function)();
    int adjustment;
    int virtualOffset;
};

extern "C" void fn_005dc0c0();
extern "C" void fn_005d7510();
extern "C" void __cdecl fn_007ff420();
extern "C" char g_0097a4cc;

extern "C" void __fastcall fn_005da640(
    void* self, int unusedEdx, const char* name, const char* category,
    MemberPointer first, MemberPointer second, int flags);

extern "C" void __cdecl fn_007f6450()
{
    // INFERRED: Member-pointer roles and object type are unknown.
    MemberPointer second = { fn_005dc0c0, -332, 0 };
    MemberPointer first = { fn_005d7510, -332, 0 };

    fn_005da640(&g_0097a4cc, -332, "WalkToPoint", "Control", first, second, 4);
    atexit(fn_007ff420);
}
