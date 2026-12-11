// =============================================================================
// renderscene__AutoRecover_00502370.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/renderscene__AutoRecover_00502370.cpp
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

// INFERRED: no class header was available, so the layouts below are minimal
// local reconstructions. The G3D types are declared locally to avoid
// guessing an include path.
namespace G3D
{
class CoordinateFrame;
class RenderDevice {
public:
    void setObjectToWorldMatrix(const CoordinateFrame& cf);
    void setPolygonOffset(double offset);
};
}

// INFERRED: object at item+0x34 with a virtual call at vtable slot 11 (+0x2c)
struct RenderableObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void render(G3D::RenderDevice* rd);
};

// INFERRED: element layout; the CoordinateFrame sits at offset 0
struct RenderItem {
    char frame[0x34];
    RenderableObj* object;   // +0x34
    float polygonOffset;     // +0x38
    void* extra;             // +0x3c
};

// The disassembly shows the caller cleaning the stack (add esp, 8), so this
// is cdecl. That overrides the __thiscall guess in the task description.
extern "C" int fn_00548fe0(void* a, G3D::RenderDevice* rd);

// INFERRED: owner class with a pointer array at +0x274 and a count at +0x278
struct RenderListOwner {
    char pad[0x274];
    RenderItem** items;
    int count;
};

extern "C" void __fastcall fn_00502370(RenderListOwner* self, int unusedEdx, G3D::RenderDevice* rd)
{
    for (int i = self->count - 1; i >= 0; --i) {
        RenderItem* item = self->items[i];
        rd->setObjectToWorldMatrix(*reinterpret_cast<const G3D::CoordinateFrame*>(item));
        rd->setPolygonOffset((double)item->polygonOffset);
        item->object->render(rd);
        fn_00548fe0(item->extra, rd);
    }
}
