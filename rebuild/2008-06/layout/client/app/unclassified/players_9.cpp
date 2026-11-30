// =============================================================================
// AutoRecover_007f1bd0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f1bd0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

extern "C" char g_00823244[];   // INFERRED: unnamed global at 0x00823244 in the original
extern "C" char g_00823258[];   // INFERRED: unnamed global at 0x00823258 in the original
extern "C" char g_00823260[];   // INFERRED: unnamed global at 0x00823260 in the original
extern "C" int __fastcall fn_004a0020(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int __cdecl atexit(void (__cdecl *)(void));
extern "C" void fn_007fbb70(void);

// INFERRED: global object at 0x970c48 is a static signal/event object constructed with 3 args
extern char g_00970c48[];

extern "C" void fn_007f1bd0(void)
{
    // INFERRED: original thiscall leaves edx unset; uninitialized dummy avoids the xor
    int unusedEdx;
    fn_004a0020(g_00970c48, unusedEdx, ((int)&g_00823244), ((int)&g_00823258), ((int)&g_00823260));
    atexit(fn_007fbb70);
}
