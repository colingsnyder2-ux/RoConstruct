// =============================================================================
// AutoRecover_004ac4c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004ac4c0.cpp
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

// INFERRED: this is boost::shared_count(Instance* p, Deleter d) for
// Creatable<Instance>::Deleter; the control block is 0x14 bytes:
// vtable, use_count, weak_count, ptr, empty deleter.
namespace RBX { class Instance; }

struct DeleterT { };

extern "C" void* fn_006a0920(int size);
extern "C" void __fastcall fn_00405e30(DeleterT* self, int unusedEdx, RBX::Instance* p);

struct CountedImpl {
    int use;
    int weak;
    RBX::Instance* ptr;
    DeleterT del;
    virtual void dispose() {}
    virtual void destroy() {}
    virtual void* get_deleter() { return 0; }
    CountedImpl(RBX::Instance* p) : use(1), weak(1), ptr(p) {}
};

struct SharedCount {
    CountedImpl* pi;
};

extern "C" SharedCount* __fastcall fn_004ac4c0(SharedCount* self, int unusedEdx, RBX::Instance* p, DeleterT d)
{
    self->pi = 0;
    try {
        self->pi = new (fn_006a0920(0x14)) CountedImpl(p);
    } catch (...) {
        fn_00405e30(&d, 0, p);
        throw;
    }
    return self;
}
