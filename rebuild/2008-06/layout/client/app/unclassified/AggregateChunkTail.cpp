// =============================================================================
// AggregateChunkTail.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AggregateChunkTail.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <new>

struct AggregateChunkTail {
    char padding0[0x24];
    void* allocation;
    char padding1[8];
    void* begin;
    void* end;
    void* capacity;

    void finish();
    void sub_004b15e0();
};

void AggregateChunkTail::sub_004b15e0()
{
    if (begin)
        ::operator delete(begin);

    begin = 0;
    end = 0;
    capacity = 0;

    ::operator delete(allocation);
    finish();
}
