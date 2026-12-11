// =============================================================================
// AutoRecover_006372d0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_006372d0.cpp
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

// INFERRED: Names, types and layouts below are guesses recovered from the disassembly; no headers were available.
#include <new>

struct ClassDescriptor;

extern "C" int fn_006a0920(int a1);                // operator new (cdecl)
extern "C" ClassDescriptor* fn_006368d0(void);     // Described<...>::classDescriptor()

// INFERRED: auto_ptr<Constraint>-like temporary passed by value (one pointer, initialised to 0)
struct AutoPtrTmp {
    void* p;
};

// ctor of TypedPropertyDescriptor<int>: (this, classDesc, name, category, auto_ptr, flags)
extern "C" void __fastcall fn_004432a0(void* self, int unusedEdx,
                                       ClassDescriptor* cd, const char* name,
                                       const char* category, AutoPtrTmp ap, int flags);

// INFERRED: getter/setter holder with a vtable (0x8482e4), size 0x18
struct GetSetHolder {
    virtual void anchor();
    void* owner;      // +4
    int   getter;     // +8
    int   pad;        // +0xc
    int   setter;     // +0x10
    int   extra;      // +0x14
};
void GetSetHolder::anchor() {}

// INFERRED: derived property descriptor (vtable 0x815988), holder pointer at +0x18
struct IntPropDescriptor {
    void*         base[6];  // base class storage up to +0x18
    GetSetHolder* holder;   // +0x18
};

extern "C" IntPropDescriptor* __fastcall fn_006372d0(IntPropDescriptor* self, int unusedEdx,
                                                     const char* name, const char* category,
                                                     int getter, int setter, int extra, int flags)
{
    AutoPtrTmp tmp;
    tmp.p = 0;
    fn_004432a0(self, 0, fn_006368d0(), name, category, tmp, flags);

    GetSetHolder* h;
    void* mem = (void*)fn_006a0920(0x18);
    if (mem) {
        GetSetHolder* g = new (mem) GetSetHolder();
        g->owner  = self;
        g->getter = getter;
        g->setter = setter;
        g->extra  = extra;
        h = g;
    } else {
        h = 0;
    }

    GetSetHolder* old = self->holder;
    if (h != old && old)
        operator delete(old);
    self->holder = h;
    return self;
}
