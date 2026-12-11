// =============================================================================
// AutoRecover_005526e0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005526e0.cpp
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

// INFERRED: no class header was provided, so the types are minimal local stand-ins.
// The target returns a G3D::ReferenceCountedPointer<Texture> by value. The single
// stack argument is the hidden return slot, and the function returns that pointer in eax.
namespace G3D
{
    class Texture;
    template <class T>
    class ReferenceCountedPointer {
    public:
        T* m_pointer;
        void* m_rc;
    };
}

struct TextureHolder; // INFERRED: owner class, holds the texture pointer at +0x28

typedef G3D::ReferenceCountedPointer<G3D::Texture> TexturePtr;

// ??0?$ReferenceCountedPointer@VTexture@G3D@@@G3D@@QAE@ABV01@@Z (copy constructor)
extern "C" TexturePtr* __fastcall fn_004f0820(TexturePtr* self, int unusedEdx, const TexturePtr* other);

extern "C" TexturePtr* __fastcall fn_005526e0(TextureHolder* self, int unusedEdx, TexturePtr* out)
{
    fn_004f0820(out, 0, reinterpret_cast<const TexturePtr*>(reinterpret_cast<char*>(self) + 0x28));
    return out;
}
