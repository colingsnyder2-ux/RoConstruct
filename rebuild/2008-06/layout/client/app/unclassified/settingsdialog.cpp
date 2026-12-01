// =============================================================================
// AutoRecover_0043d560.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0043d560.cpp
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

extern "C" char g_008147a4[];   // INFERRED: unnamed global at 0x008147a4 in the original
extern "C" char g_008147ac[];   // INFERRED: unnamed global at 0x008147ac in the original
extern "C" char g_0081480c[];   // INFERRED: unnamed global at 0x0081480c in the original
struct Local_0043d560 {
    void* vtbl;
    char pad[0x300]; // INFERRED: size covers offsets touched (0x20, 0x118)
};

extern "C" void* __fastcall fn_0043b400(Local_0043d560* self, int unusedEdx, int arg1, int arg2);

extern "C" Local_0043d560* __fastcall fn_0043d560(Local_0043d560* self, int unusedEdx, int arg1, int arg2)
{
    fn_0043b400(self, 0, arg1, arg2);
    // INFERRED: derived-class ctor resetting vtables (primary, +0x20, +0x118)
    *(void**)self = (void*)((int)&g_0081480c);
    *(void**)((char*)self + 0x20) = (void*)((int)&g_008147ac);
    *(void**)((char*)self + 0x118) = (void*)((int)&g_008147a4);
    return self;
}
