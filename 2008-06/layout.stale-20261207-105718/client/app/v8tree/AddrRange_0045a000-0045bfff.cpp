// =============================================================================
// AutoRecover_0045b8c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/AddrRange_0045a000-0045bfff.cpp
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

// INFERRED: this is boost::shared_count::shared_count(Instance* p, Creatable<Instance>::Deleter d).
// It allocates an sp_counted_impl_pd block (0x14 bytes: vtable, use_count, weak_count, ptr, deleter).
// On exception it runs the deleter on p and rethrows.

namespace RBX
{
    class Instance;
}

struct DeleterStub {
    // INFERRED: empty functor passed by value (occupies one stack dword)
    char pad;
};

struct SharedCountStub {
    void* pi_;
};

struct CountedImplStub {
    const void* const* vtbl;
    int use_count;
    int weak_count;
    RBX::Instance* ptr;
    // deleter is empty; block size is 0x14 (padded by the allocator call)
};

// INFERRED: callee is operator new(0x14); the disassembly shows a single pushed argument.
extern "C" void* fn_006a0920(int size);

// vtable of sp_counted_impl_pd<Instance*, Creatable<Instance>::Deleter>
// INFERRED: unknown global, declared as an array so its address is the vtable pointer.
extern "C" const void* const g_0081987c[];

// RBX::Creatable<RBX::Instance>::Deleter::operator()(Instance*)
extern "C" void __fastcall fn_00405e30(DeleterStub* self, int unusedEdx, RBX::Instance* p);

extern "C" SharedCountStub* __fastcall fn_0045b8c0(SharedCountStub* self, int unusedEdx,
                                                   RBX::Instance* p, DeleterStub d)
{
    self->pi_ = 0;
    try {
        CountedImplStub* impl = (CountedImplStub*)fn_006a0920(0x14);
        if (impl) {
            impl->use_count = 1;
            impl->weak_count = 1;
            impl->vtbl = g_0081987c;
            impl->ptr = p;
        }
        self->pi_ = impl;
    }
    catch (...) {
        fn_00405e30(&d, 0, p);
        throw;
    }
    return self;
}
