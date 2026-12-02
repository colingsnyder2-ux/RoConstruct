// =============================================================================
// AutoRecover_006798b0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_006798b0.cpp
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

extern "C" int fn_006a0920(int a1, int a2, int a3, int a4, int a5);
extern "C" int __fastcall fn_006790b0(void* self, int unusedEdx, int a1, int a2);

struct Node {
    Node* owner;
};

struct Obj {
    Node* node;
};

// INFERRED: __thiscall ctor, one stack arg forwarded to fn_006790b0 with a 0.0f float; node alloc size 4 with back pointer
extern "C" Obj* __fastcall fn_006798b0(Obj* self, int unusedEdx, int arg1)
{
    Node* n = (Node*)fn_006a0920(4, 0, 0, 0, 0);
    if (n)
        n->owner = (Node*)self;
    self->node = n;
    float zero = 0.0f;
    fn_006790b0(self, 0, arg1, (int)&zero);
    return self;
}
