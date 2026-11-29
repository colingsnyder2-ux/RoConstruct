// =============================================================================
// AutoRecover_007f12c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f12c0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: callee is a true __thiscall member (no edx setup in the original); a member decl
struct Chatted_Event { int run(int a1, int a2, int a3); };
#pragma comment(linker, "/alternatename:?run@Chatted_Event@@QAEHHHH@Z=_fn_00492890")

extern "C" void fn_007fb770(void);
extern Chatted_Event g_0096fca0_obj;
extern "C" int __cdecl atexit(void (__cdecl *)(void));

// INFERRED: static initializer registering the "Chatted" event (message, recipient), then atexit destructor
extern "C" void fn_007f12c0(void)
{
    g_0096fca0_obj.run((int)"Chatted", (int)"message", (int)"recipient");
    atexit(fn_007fb770);
}
