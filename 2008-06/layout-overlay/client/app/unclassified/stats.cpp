// =============================================================================
// AutoRecover_005c91b0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005c91b0.cpp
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

// INFERRED: shared-count style control block (vptr, use=1, weak=1, ptr); the real type name is unknown.
extern "C" void* fn_006a0920(unsigned size);

struct CountedBlock2008 {
    virtual ~CountedBlock2008() {}
    int use;
    int weak;
    int ptr;
};

struct Holder2008 {
    CountedBlock2008* block;
};

extern "C" Holder2008* __fastcall fn_005c91b0(Holder2008* self, int unusedEdx, int arg1, int arg2)
{
    self->block = 0;
    CountedBlock2008* b = (CountedBlock2008*)fn_006a0920(0x14);
    if (b) {
        b->use = 1;
        b->weak = 1;
        b->ptr = arg1;
        // vptr set by compiler-emitted store (0x839bec)
    }
    self->block = b;
    return self;
}
