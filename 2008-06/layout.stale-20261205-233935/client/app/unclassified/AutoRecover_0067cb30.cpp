// =============================================================================
// AutoRecover_0067cb30.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0067cb30.cpp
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

// INFERRED: 8-byte element sorted by its float at offset 4 (ascending insertion sort,
// the std::sort small-range case). The first field is an opaque payload.
struct SortElem8 {
    int payload;
    float key;
};

extern "C" void fn_0067cb30(SortElem8* first, SortElem8* last)
{
    if (first == last)
        return;
    for (SortElem8* it = first + 1; it != last; ++it) {
        SortElem8 val = *it;
        if (val.key < first->key) {
            // shift the whole prefix up by one and put val at the front
            for (SortElem8* p = it; p != first; --p)
                *p = *(p - 1);
            *first = val;
        } else {
            // unguarded linear insert
            SortElem8* hole = it;
            while (val.key < (hole - 1)->key) {
                *hole = *(hole - 1);
                --hole;
            }
            *hole = val;
        }
    }
}
