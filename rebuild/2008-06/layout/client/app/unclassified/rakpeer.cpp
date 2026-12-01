// =============================================================================
// AutoRecover_004c6710.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004c6710.cpp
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

// INFERRED: boost::multi_index::detail::ordered_index_node_impl::decrement over nodes whose

extern "C" void fn_004c6710(unsigned int*& x)
{
    if ((x[0] & 1u) == 0 && (unsigned int*)(((unsigned int*)(x[0] & ~1u))[0] & ~1u) == x) {
        x = (unsigned int*)x[2];
    } else if (x[1]) {
        unsigned int* y = (unsigned int*)x[1];
        while (y[2]) y = (unsigned int*)y[2];
        x = y;
    } else {
        unsigned int* y = (unsigned int*)(x[0] & ~1u);
        while (x == (unsigned int*)y[1]) {
            x = y;
            y = (unsigned int*)(y[0] & ~1u);
        }
        x = y;
    }
}
