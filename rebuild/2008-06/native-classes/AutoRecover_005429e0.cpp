// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/libs/g3d-6.09/source/include

// INFERRED: no class header was available. The layout is a guess from the disassembly:
// two bytes, a float at +4, and a G3D::ReferenceCountedPointer<Texture> at +8.
struct TexturePtrOpaque {
    void* ptr;
};

struct TextureSlot {
    char  b0;
    char  b1;
    float f;
    TexturePtrOpaque tex;
};

#include <G3D/ReferenceCount.h>
#include <GLG3D/Texture.h>
// 004f0820: G3D::ReferenceCountedPointer<G3D::Texture> copy constructor (registry mangled name).

// INFERRED: this is a copy constructor of an unnamed class, so it takes the
// source object by pointer and returns the destination.
extern "C" TextureSlot* __fastcall fn_005429e0(TextureSlot* self, int unusedEdx, const TextureSlot* other)
{
    self->b0 = other->b0;
    self->b1 = other->b1;
    self->f  = other->f;
    new (&self->tex) G3D::ReferenceCountedPointer<G3D::Texture>(*reinterpret_cast<const G3D::ReferenceCountedPointer<G3D::Texture>*>(&other->tex)); // 004f0820
    return self;
}
