// =============================================================================
// AutoRecover_006700e0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_006700e0.cpp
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

// INFERRED: all class/layout names below are guesses from the disassembly
// (no headers were provided).

extern "C" void __fastcall fn_0045ad90(void* self, int unusedEdx); // ReferenceCountedObject::zeroWeakPointers

struct RcObj;

// INFERRED: G3D::ReferenceCountedPointer-like smart pointer
struct RcPtr {
    RcObj* p;
    RcPtr() {} // intentionally uninitialised (used as an out-parameter)
    inline ~RcPtr();
};

struct RcObj {
    virtual ~RcObj() {}
    long refCount; // +4
    int  pad8;     // +8 (weak pointer list)
    std::string name; // +0xc
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void getChild(RcPtr* out, int arg) {} // slot 6 (+0x18)
};

extern "C" long __stdcall InterlockedDecrement(volatile long*);

inline RcPtr::~RcPtr()
{
    RcObj* o = p;
    if (o) {
        if (InterlockedDecrement(&o->refCount) == 0) {
            fn_0045ad90(p, 0);
            if (p) delete p;
        }
        p = 0;
    }
}

// INFERRED: owner object: +4 an int id, +8 a std::string
struct Owner {
    int         unk0;
    int         id;
    std::string name;
};

extern "C" void __fastcall fn_006700e0(Owner* self, int unusedEdx, int arg1, RcPtr arg2)
{
    if (arg2.p == 0) {
        self->name = "";  // INFERRED: literal at 0x80b716
        return;
    }
    self->name = arg2.p->name;
    RcPtr child;
    arg2.p->getChild(&child, self->id);
}
