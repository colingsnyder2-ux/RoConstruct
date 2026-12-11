// =============================================================================
// AutoRecover_00575820.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00575820.cpp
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

// INFERRED: layout of the inner object and the owning class is unknown;
// only the accessed offsets are modeled.
struct fn_00575820_Inner {
    char pad[0x1b4];
    int state;
};

struct fn_00575820_Self {
    char pad[0x20c];
    fn_00575820_Inner* inner;
};

extern "C" bool __fastcall fn_00575820(fn_00575820_Self* self, int unusedEdx)
{
    return self->inner->state == 1;
}
