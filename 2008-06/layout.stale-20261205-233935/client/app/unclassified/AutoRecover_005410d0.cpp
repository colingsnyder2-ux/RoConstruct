// =============================================================================
// AutoRecover_005410d0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005410d0.cpp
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

// INFERRED: no class header was provided, so this is a minimal local mirror of
// G3D::ReferenceCountedPointer<G3D::Texture>. Its layout is a single pointer member.
// setPointer is declared but not defined, so it links to the original symbol
// ?setPointer@?$ReferenceCountedPointer@VTexture@G3D@@@G3D@@AAEXPAVTexture@2@@Z (0x598fa0).
namespace G3D
{

class Texture;

template <class T>
class ReferenceCountedPointer {
public:
    T* m_pointer;
    void setPointer(T* p);
};

typedef ReferenceCountedPointer<Texture> TexturePtr;

} // namespace G3D

// INFERRED: this is the ReferenceCountedPointer<Texture> copy constructor.
// It sets m_pointer to NULL, calls setPointer(other.m_pointer), and returns this.
extern "C" G3D::TexturePtr* __fastcall fn_005410d0(G3D::TexturePtr* self, int unusedEdx, G3D::TexturePtr* other)
{
    self->m_pointer = 0;
    self->setPointer(other->m_pointer);
    return self;
}
