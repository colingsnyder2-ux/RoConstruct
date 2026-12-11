// =============================================================================
// AutoRecover_004b1dc0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004b1dc0.cpp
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

// INFERRED: file-local mimic of boost::function<void(shared_ptr<Instance>)>
// (vtable pointer at +0, functor buffer at +8) and of boost::any::holder<>,
// because the vendor boost headers are not available here.
struct FnVTable {
    void (__cdecl *manager)(const void* in, void* out, int op);
};

union FnBuffer {
    double align;
    char data[8];
};

struct FnBase {
    FnVTable* vtable;
    FnBuffer functor;

    __forceinline FnBase(const FnBase& f) : vtable(0)
    {
        if (f.vtable) {
            vtable = f.vtable;
            f.vtable->manager(&f.functor, &functor, 0);
        }
    }
    ~FnBase()
    {
        if (vtable)
            vtable->manager(&functor, &functor, 2);
    }
};

struct AnyPlaceholder {
    virtual ~AnyPlaceholder() {}
};

struct AnyHolder : AnyPlaceholder {
    FnBase held;
    __forceinline AnyHolder(const FnBase& value) : held(value) {}

    // INFERRED: placement new without throw() so no null test is emitted.
    static __forceinline void* operator new(size_t, void* p) { return p; }
    static __forceinline void operator delete(void*, void*) {}
};

extern "C" AnyHolder* __fastcall fn_004b1dc0(AnyHolder* self, int unusedEdx, const FnBase* value)
{
    return new (self) AnyHolder(*value);
}
