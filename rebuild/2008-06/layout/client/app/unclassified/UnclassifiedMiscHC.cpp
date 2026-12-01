// =============================================================================
// AutoRecover_0054ae90.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0054ae90.cpp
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

// INFERRED: the class is unknown. The code reads a pointer at offset 0 of
// `this` and returns the address of the dword at that index, like an
// element accessor.
struct DwordArrayHolder {
    unsigned int* data;
};

// INFERRED: the dead `xor eax,eax / jne` loops in the disassembly are no-op
// compiler artifacts, so there is nothing to write for them.
extern "C" unsigned int* __fastcall fn_0054ae90(DwordArrayHolder* self, int unusedEdx, int index)
{
    return self->data + index;
}
