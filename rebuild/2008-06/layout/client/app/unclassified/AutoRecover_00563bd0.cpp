// =============================================================================
// AutoRecover_00563bd0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00563bd0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: the target is a compiler-generated adjustor thunk for
// INFERRED: the thunk never reads or pops its stack argument (the deleting flags).
// INFERRED: C++ source cannot write to ecx directly. The thunk is therefore

extern "C" void* __cdecl fn_00565590();

extern "C" void* __cdecl fn_00563bd0()
{
    // adjustor{20}: forward to the vector deleting destructor of the full object.
    return fn_00565590();
}
