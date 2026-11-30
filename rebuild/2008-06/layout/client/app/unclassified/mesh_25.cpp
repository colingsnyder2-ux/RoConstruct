// =============================================================================
// AutoRecover_007f26e0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f26e0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#pragma optimize("g", off)
extern "C" int __fastcall fn_00551600(void* self);
extern "C" void __cdecl fn_007fc660(void);
extern "C" int __cdecl _atexit(void (__cdecl *)(void));
extern "C" char g_00973934[];

extern "C" void fn_007f26e0(void)
{
    // INFERRED: callee is thiscall with no stack args actually pushed
    fn_00551600((void*)g_00973934);
    _atexit(fn_007fc660);
}
