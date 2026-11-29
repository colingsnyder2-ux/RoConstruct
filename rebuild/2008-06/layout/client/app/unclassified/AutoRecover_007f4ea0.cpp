// =============================================================================
// AutoRecover_007f4ea0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f4ea0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: Each three-word argument is a member-function pointer.
struct MemberPointer {
    void (*function)();
    int adjustment;
    int virtualOffset;
};

extern "C" void fn_005a05c0();
extern "C" void fn_005a5200();
extern "C" void __cdecl fn_007fe0b0();
extern "C" int __cdecl atexit(void (__cdecl*)());
extern "C" char g_009769d8;

extern "C" int __fastcall fn_005a3be0(
    void* self, int unusedEdx, const char* name, const char* category,
    MemberPointer getter, MemberPointer setter, int flags);

extern "C" void __cdecl fn_007f4ea0()
{
    MemberPointer setter = {fn_005a5200, 0, 0};
    MemberPointer getter = {fn_005a05c0, 0, 0};
    fn_005a3be0(&g_009769d8, 0, "CurrentCamera", "Data", getter, setter, 5);
    atexit(fn_007fe0b0);
}
