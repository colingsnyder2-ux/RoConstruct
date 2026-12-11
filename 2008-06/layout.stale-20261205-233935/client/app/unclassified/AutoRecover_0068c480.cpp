// =============================================================================
// AutoRecover_0068c480.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0068c480.cpp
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

namespace Ogre
{
class Matrix4;
class __declspec(dllimport) Camera {
public:
    const Matrix4& getViewMatrix(bool) const;
};
}

#define P4(n) virtual void n##a(); virtual void n##b(); virtual void n##c(); virtual void n##d();

// INFERRED: vtable layout from slot offsets 0x68/0x6c (sink) and 0x148 (camera); padding slots unused
struct ViewSink {
    P4(a) P4(b) P4(c) P4(d) P4(e) P4(f)
    virtual void padg(); virtual void padh();
    virtual void setViewMatrix(const Ogre::Matrix4* m);
    virtual void setSecond(const void* p);
};

struct CameraV {
    P4(a) P4(b) P4(c) P4(d) P4(e) P4(f) P4(g) P4(h) P4(i) P4(j)
    P4(k) P4(l) P4(m) P4(n) P4(o) P4(p) P4(q) P4(r) P4(s)
    virtual void padt(); virtual void padu();
    virtual const void* getSecond();
};

// INFERRED: layout from disassembly
struct ViewOwner {
    char pad0[0x34];
    ViewSink* sink;
    char pad1[0xb8 - 0x38];
    Ogre::Camera* camera;
    char pad2[0x41d8 - 0xbc];
    bool dirtyView;
    bool dirtySecond;
};

extern "C" void __fastcall fn_0068c480(ViewOwner* self, int unusedEdx)
{
    if (self->dirtyView) {
        self->sink->setViewMatrix(&self->camera->getViewMatrix(true));
        self->dirtyView = false;
    }
    if (self->dirtySecond) {
        self->sink->setSecond(((CameraV*)self->camera)->getSecond());
        self->dirtySecond = false;
    }
}
