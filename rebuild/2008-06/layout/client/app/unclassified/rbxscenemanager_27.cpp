// =============================================================================
// AutoRecover_007f9100.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f9100.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

typedef void (__thiscall *StrCtor)(void*, const char*);

// INFERRED: imported std::string(const char*) constructor, called through the IAT
extern StrCtor g_strCtorImport;

// INFERRED: global string object at 0x97dc3c
extern char g_0097dc3c[];

// INFERRED: destructor thunk registered with atexit
extern "C" void fn_008015a0(void);

extern "C" int __cdecl atexit(void (__cdecl *)(void));

extern "C" void fn_007f9100(void)
{
    g_strCtorImport(g_0097dc3c, "RbxSceneManager");
    atexit(fn_008015a0);
}
