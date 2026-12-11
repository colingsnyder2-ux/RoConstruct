// =============================================================================
// AutoRecover_0067c800.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0067c800.cpp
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

// INFERRED: 8-byte element {payload, float sort key at +4}; 3-element sorting network, cdecl.
struct KeyedPair {
    int value;
    float key;
};

static inline void swapPair(KeyedPair* a, KeyedPair* b)
{
    if (a != b) {
        KeyedPair t = *a;
        *a = *b;
        *b = t;
    }
}

extern "C" void fn_0067c800(KeyedPair* a, KeyedPair* b, KeyedPair* c)
{
    if (a->key > b->key)
        swapPair(b, a);
    if (b->key > c->key)
        swapPair(c, b);
    if (a->key > b->key)
        swapPair(b, a);
}
