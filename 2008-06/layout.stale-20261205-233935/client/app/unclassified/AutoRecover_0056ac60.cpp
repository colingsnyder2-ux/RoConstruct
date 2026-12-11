// =============================================================================
// AutoRecover_0056ac60.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0056ac60.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <new>

struct SlotList; // INFERRED: boost::signals connection_slot_pair std::list, sentinel head at +0, extra node pointer at +0x14

extern "C" void __fastcall fn_0056a870(SlotList* self, int unusedEdx); // list::clear

struct SlotList {
    void* head;      // +0x00 sentinel node
    int pad[4];
    void* extra;     // +0x14
    ~SlotList();
};

// INFERRED: std::list destructor; the SEH frame (state 0) in the original is not reproduced here
SlotList::~SlotList()
{
    fn_0056a870(this, 0);
    ::operator delete(extra);
    extra = 0;
    ::operator delete(head);
}

extern "C" void __fastcall fn_0056ac60(SlotList* self, int unusedEdx)
{
    self->~SlotList();
}
