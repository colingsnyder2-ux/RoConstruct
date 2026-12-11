// =============================================================================
// AutoRecover_00541090.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00541090.cpp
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

struct Fn541090Self {
    int field0;
    int field4; // INFERRED: only member touched, cleared at +4
};

extern "C" void __fastcall fn_00541090(Fn541090Self* self, int unusedEdx)
{
    // INFERRED: the original has a never-taken `xor eax,eax; jne self` loop
    // (likely an assert/debug stub). Not reproduced here.
    self->field4 = 0;
}
