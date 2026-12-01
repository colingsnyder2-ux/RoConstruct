// =============================================================================
// AutoRecover_00659f60.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00659f60.cpp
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

// INFERRED: 8-byte POD element
struct Elem8 {
    int a;
    int b;
};

inline void* operator_new_place(size_t, void* p) { return p; }

extern "C" Elem8* fn_00659f60(Elem8* first, Elem8* last, Elem8* dest)
{
    if (first != last) {
        do {
            if (dest) {
                dest->a = first->a;
                dest->b = first->b;
            }
            ++first;
            ++dest;
        } while (first != last);
    }
    return dest;
}
