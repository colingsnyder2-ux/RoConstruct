// =============================================================================
// AutoRecover_0067ca20.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0067ca20.cpp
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

// INFERRED: 8-byte POD element, copy-constructed via placement new in a fill_n loop
struct Elem8 {
    unsigned int a;
    unsigned int b;
};

extern "C" void fn_0067ca20(Elem8* dest, unsigned int count, const Elem8* value)
{
    if (count > 0) {
        do {
            if (dest) {
                dest->a = value->a;
                dest->b = value->b;
            }
            --count;
            ++dest;
        } while (count > 0);
    }
}
