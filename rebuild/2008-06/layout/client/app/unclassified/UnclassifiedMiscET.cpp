// =============================================================================
// AutoRecover_005425f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005425f0.cpp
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

namespace G3D
{
    // INFERRED: minimal local stand-in for G3D::AtomicInt32 (real header not shown)
    class AtomicInt32 {
    public:
        int value;
        void increment();
    };
}

// INFERRED: referenced object has a G3D::AtomicInt32 refcount at offset 4
struct RefCountedObj {
    int vtableOrPad;
    G3D::AtomicInt32 refCount;
};

// INFERRED: intrusive smart-pointer-like holder; pointer stored at offset 0
struct RefHolder {
    RefCountedObj* ptr;
};

// INFERRED: the disassembly pushes no stack args for this call (release of current pointer)
extern "C" int __fastcall fn_00542580(void* self, int unusedEdx);

extern "C" void __fastcall fn_005425f0(RefHolder* self, int unusedEdx, RefCountedObj* p)
{
    if (p != self->ptr) {
        fn_00542580(self, 0);
        if (p) {
            self->ptr = p;
            self->ptr->refCount.increment();
        }
    }
}
