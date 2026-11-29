// =============================================================================
// AutoRecover_00547020.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00547020.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <set>

// INFERRED: the owning class is unknown. The disassembly only shows a std::set<int>
// at offset 0xc, whose _Tree destructor is called; the 12 bytes before it are padding.
struct Holder547020 {
    int pad[3];
    std::set<int> items;
};

extern "C" void __fastcall fn_00547020(Holder547020* self, int unusedEdx)
{
    typedef std::set<int> IntSet;
    self->items.~IntSet();
}
