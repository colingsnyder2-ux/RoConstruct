// =============================================================================
// AutoRecover_007f1830.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f1830.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <stdlib.h>

#pragma pointers_to_members(full_generality, multiple_inheritance)

// INFERRED: multiple-inheritance class so &C::m is an 8-byte member pointer (ptr, adj),
// which gives the push order name, "Data", ptr, adj, 0, 5 seen in the original.
struct B1 { virtual void a(); };
struct B2 { virtual void b(); };
struct C : B1, B2 { void m(); };

// INFERRED: thiscall member helper standing in for fn_0049aa60 (object at 0x970388).
// A member call leaves edx untouched, as the original does.
struct Obj { void run(const char* name, const char* type, void (C::*fn)(), int a, int b); };

extern Obj g_00970388; // INFERRED: global object at 0x970388
extern "C" void fn_007fb7c0();

extern "C" void fn_007f1830()
{
    g_00970388.run("LocalPlayer", "Data", &C::m, 0, 5); // INFERRED: &C::m is the function at 0x48a660
    atexit(fn_007fb7c0);
}
