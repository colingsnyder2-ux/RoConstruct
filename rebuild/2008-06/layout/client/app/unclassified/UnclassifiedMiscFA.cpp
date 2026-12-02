// =============================================================================
// AutoRecover_0041ae30.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0041ae30.cpp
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

// INFERRED: boost::shared_ptr<T> ctor(T* p): sp_counted_base_impl<T*, checked_deleter<T>> with use=1, weak=1, ptr at +0xc.
extern "C" void* fn_006a0920(unsigned size); // operator new, cdecl (only 1 arg is actually used)

struct CountedBase {
    int use;
    int weak;
    void* ptr;
    virtual ~CountedBase() {}
    virtual void dispose() {}
    virtual void destroy() {}
};

struct SharedPtrHolder {
    CountedBase* pn;
};

extern "C" SharedPtrHolder* __fastcall fn_0041ae30(SharedPtrHolder* self, int unusedEdx, void* p)
{
    self->pn = 0;
    CountedBase* c = (CountedBase*)fn_006a0920(0x10);
    if (c) {
        c->use = 1;
        c->weak = 1;
        c->ptr = p;
    }
    self->pn = c;
    return self;
}
