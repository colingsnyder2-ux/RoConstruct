// =============================================================================
// AutoRecover_00456410.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00456410.cpp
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

// INFERRED: shared_count ctor from (pointer, deleter), as boost sp_counted_impl_pd; the catch calls deleter(p) and rethrows.
struct Instance;
struct Deleter {
    void operator()(Instance* p) const;
};

struct sp_counted_base {
    virtual ~sp_counted_base() {}
    virtual void dispose() = 0;
    int use_count;
    int weak_count;
};

// INFERRED: vtable comes from this real class instead of a hardcoded address.
struct sp_counted_impl : sp_counted_base {
    Instance* ptr;
    sp_counted_impl(Instance* p) : ptr(p) { use_count = 1; weak_count = 1; }
    virtual void dispose() { Deleter()(ptr); }
};

extern "C" void* fn_006a0920(int size);

struct shared_count {
    sp_counted_base* pi;
};

extern "C" shared_count* __fastcall fn_00456410(shared_count* self, int unusedEdx, Instance* p, Deleter d)
{
    self->pi = 0;
    try {
        void* mem = fn_006a0920(0x14);
        sp_counted_base* b = 0;
        if (mem)
            b = new (mem) sp_counted_impl(p);
        self->pi = b;
    } catch (...) {
        d(p);
        throw;
    }
    return self;
}
