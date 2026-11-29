// =============================================================================
// AutoRecover_00540a80.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00540a80.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: this is a std::set<int> default constructor wrapper. It calls
// _Tree(const less<int>&, const allocator<int>&) with two empty-object
// temporaries. The allocator reference comes from an identical-COMDAT-folded
// stub (named XMin in the symbol table) called on a one-byte local.

extern "C" void* __fastcall fn_0054e310(void* self, int unusedEdx);
extern "C" void* __fastcall fn_00541db0(void* self, int unusedEdx, void* lessRef, void* allocRef);

extern "C" void* __fastcall fn_00540a80(void* self, int unusedEdx)
{
    char allocObj;
    char lessObj;
    void* allocRef = fn_0054e310(&allocObj, 0);
    fn_00541db0(self, 0, &lessObj, allocRef);
    return self;
}
