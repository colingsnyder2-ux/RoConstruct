// =============================================================================
// AutoRecover_00406ed0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00406ed0.cpp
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

// INFERRED: this is boost::shared_count::shared_count(Instance* p, Creatable<Instance>::Deleter d).
// It allocates a 0x14-byte sp_counted_impl_pd (vtable, use=1, weak=1, px, empty deleter).
// If the allocation or construction throws, it calls d(p) and rethrows.

namespace RBX
{
    class Instance;
    template<class T> struct Creatable {
        struct Deleter {
            void operator()(Instance* p);
        };
    };
}

// INFERRED: the callee is really an operator-new style allocator taking only the size
// (the disassembly pushes a single argument, 0x14, and pops 4 bytes).
extern "C" void* fn_006a0920(int size);

typedef RBX::Creatable<RBX::Instance>::Deleter InstDeleter;

// INFERRED: counted-base layout with vtable at 0x80b3f8
struct sp_counted_base_local {
    virtual void dispose() = 0;
    virtual void destroy() = 0;
    virtual void* get_deleter() = 0;
    int use_count_;
    int weak_count_;
};

struct sp_counted_impl_pd_local : public sp_counted_base_local {
    RBX::Instance* ptr_;
    InstDeleter del_;

    sp_counted_impl_pd_local(RBX::Instance* p, InstDeleter d)
        : ptr_(p), del_(d)
    {
        use_count_ = 1;
        weak_count_ = 1;
    }
    virtual void dispose() { del_(ptr_); }
    virtual void destroy() { delete this; }
    virtual void* get_deleter() { return 0; }
};

struct shared_count_local {
    sp_counted_base_local* pi_;
};

extern "C" shared_count_local* __fastcall fn_00406ed0(shared_count_local* self, int unusedEdx,
                                                      RBX::Instance* p, InstDeleter d)
{
    self->pi_ = 0;
    try {
        void* mem = fn_006a0920(0x14);
        sp_counted_impl_pd_local* obj = 0;
        if (mem)
            obj = new (mem) sp_counted_impl_pd_local(p, d);
        self->pi_ = obj;
    } catch (...) {
        d(p);
        throw;
    }
    return self;
}
