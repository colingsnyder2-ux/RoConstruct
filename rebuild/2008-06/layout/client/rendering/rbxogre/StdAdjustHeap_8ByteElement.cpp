// =============================================================================
// StdAdjustHeap_8ByteElement.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/rbxogre/StdAdjustHeap_8ByteElement.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: element is an 8-byte pair whose second dword is a float sort key.
struct HeapElem {
    int   first;
    float key;
};

// INFERRED: the disassembly shows a plain cdecl call with 5 stack args
// (base, hole, top, value by value as 2 dwords), caller pops 0x14.
// This is the push_heap step.
extern "C" void fn_0067c640(HeapElem* base, int hole, int top, HeapElem value);

// INFERRED: std::__adjust_heap on 8-byte elements, compared by the float key.
extern "C" void fn_0067c780(HeapElem* first, int holeIndex, int len, HeapElem value)
{
    int topIndex = holeIndex;
    int child = 2 * holeIndex + 2;
    while (child < len) {
        // INFERRED: comparator written as greater-than on [child-1] vs [child]
        if (first[child - 1].key > first[child].key)
            --child;
        first[holeIndex] = first[child];
        holeIndex = child;
        child = 2 * (child + 1);
    }
    if (child == len) {
        first[holeIndex] = first[len - 1];
        holeIndex = len - 1;
    }
    fn_0067c640(first, holeIndex, topIndex, value);
}
