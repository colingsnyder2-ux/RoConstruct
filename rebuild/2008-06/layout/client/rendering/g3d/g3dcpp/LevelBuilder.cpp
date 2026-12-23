// =============================================================================
// LevelBuilder.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/LevelBuilder.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <G3D/ReferenceCountedObject.h>
#include <windows.h>

// INFERRED: minimal local stand-ins for the types involved (no headers were provided).
struct RcObject {
    virtual void* deleting_dtor(unsigned flags) = 0;
    volatile LONG refCount;
};

struct LevelPtr {
    RcObject* p;
    ~LevelPtr();
};

struct DerivedBuilder {
    void* vtbl;
    char  base[0x1c];
    float f20;
    int   i24;
};

// INFERRED: vtable of the derived builder class (unknown global at 0x00827194)
extern "C" void* g_00827194[];

// ReferenceCountedObject::zeroWeakPointers

// LevelBuilder::LevelBuilder(ReferenceCountedPointer<Level>&, 3 floats by value, int)
extern "C" DerivedBuilder* __fastcall fn_00500d80(DerivedBuilder* self, int unusedEdx,
                                                  LevelPtr& level,
                                                  float x, float y, float z,
                                                  int arg);

inline LevelPtr::~LevelPtr()
{
    if (p) {
        if (InterlockedDecrement(&p->refCount) == 0) {
            ((G3D::ReferenceCountedObject*)p)->ReferenceCountedObject_zeroWeakPointers();
            if (p)
                p->deleting_dtor(1);
        }
    }
}

extern "C" DerivedBuilder* __fastcall fn_004fdaf0(DerivedBuilder* self, int unusedEdx,
                                                  LevelPtr level,
                                                  float a, float y, float b,
                                                  int arg5, int arg6, float arg7)
{
    const float* p1 = (b < a) ? &b : &a;
    const float* p2 = (b < a) ? &b : &a;
    fn_00500d80(self, 0, level, *p2, y, *p1, arg5);
    self->f20 = arg7;
    self->vtbl = g_00827194; // INFERRED: vtable of derived class
    self->i24 = arg6;
    return self;
}
