// =============================================================================
// AutoRecover_00553380.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00553380.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: std::for_each over vector<EdgePlus> (0x28-byte elements), checked iterators (8 bytes), 8-byte functor returned by value
struct EdgeIter { void* proxy; char* ptr; };
struct EdgeFunc { int a; int b; };

extern "C" char* fn_005534c0(EdgeIter* it);
extern "C" int __fastcall fn_005534e0(void* self, int unusedEdx, int a1);

extern "C" EdgeFunc fn_00553380(EdgeIter first, EdgeIter last, EdgeFunc func)
{
    char* p = fn_005534c0(&first);
    char* e = fn_005534c0(&last);
    for (; p != e; p += 0x28)
        fn_005534e0(&func, 0, (int)p);
    return func;
}
