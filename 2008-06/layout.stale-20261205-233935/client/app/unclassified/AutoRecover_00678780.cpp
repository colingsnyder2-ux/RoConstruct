// =============================================================================
// AutoRecover_00678780.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00678780.cpp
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

// INFERRED: std::__adjust_heap shape (sift down to leaf, then push-heap via fn_00678660)
extern "C" void fn_00678660(float* first, int hole, int top, float value);

extern "C" void fn_00678780(float* first, int hole, int len, float value)
{
    int top = hole;
    int child = 2 * hole + 2;
    while (child < len) {
        if (first[child - 1] > first[child])
            --child;
        first[hole] = first[child];
        hole = child;
        child = 2 * child + 2;
    }
    if (child == len) {
        first[hole] = first[len - 1];
        hole = len - 1;
    }
    fn_00678660(first, hole, top, value);
}
