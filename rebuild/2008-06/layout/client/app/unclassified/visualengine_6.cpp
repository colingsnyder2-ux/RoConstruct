// =============================================================================
// AutoRecover_00678910.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00678910.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: the disassembly pushes only 4 stack args (add esp,0x10) and the caller pops them,
// so the callee is declared as a plain cdecl helper rather than the 7-arg __fastcall form.
extern "C" void __cdecl fn_00678780(float* first, int parent, int count, float value);

// INFERRED: this is a make_heap over a float range: sift down from count/2 - 1 to 0.
extern "C" void fn_00678910(float* first, float* last)
{
    int count = (int)(last - first);
    int parent = count / 2;
    while (parent > 0)
    {
        --parent;
        fn_00678780(first, parent, count, first[parent]);
    }
}
