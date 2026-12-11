// =============================================================================
// AutoRecover_0054c030.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0054c030.cpp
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

// INFERRED: the object's first dword is a pointer to an array of 0x18-byte elements,
// and the function returns the address of element [index].
// The two never-taken self-loops (xor/jne) in the disassembly have no source-level
// equivalent that survives /O2, so they are not reproduced.
struct Elem24 {
    char data[0x18];
};

struct Elem24Array {
    Elem24* items;
};

extern "C" Elem24* __fastcall fn_0054c030(Elem24Array* self, int unusedEdx, int index)
{
    return self->items + index;
}
