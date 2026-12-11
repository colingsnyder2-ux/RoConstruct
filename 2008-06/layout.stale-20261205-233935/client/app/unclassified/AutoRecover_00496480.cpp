// =============================================================================
// AutoRecover_00496480.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00496480.cpp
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

#include <string>
#include <intrin.h>

// INFERRED: two shared_ptr-like (ptr, control block) pairs; control block has an int count at +4
struct FnCtrl_00496480 {
    int vtbl;
    volatile long count;
};

struct Fn_00496480 {
    std::string a;
    std::string b;
    void* p0;
    FnCtrl_00496480* c0;
    void* p1;
    FnCtrl_00496480* c1;
};

extern "C" Fn_00496480* __fastcall fn_00496480(Fn_00496480* self, int unusedEdx, const Fn_00496480* src)
{
    new (&self->a) std::string(src->a);
    new (&self->b) std::string(src->b);
    self->p0 = src->p0;
    self->c0 = src->c0;
    if (self->c0)
        _InterlockedIncrement(&self->c0->count);
    self->p1 = src->p1;
    self->c1 = src->c1;
    if (self->c1)
        _InterlockedIncrement(&self->c1->count);
    return self;
}
