// =============================================================================
// gimage__AutoRecover_0045acc0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/gimage__AutoRecover_0045acc0.cpp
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

#include <new>

namespace G3D
{
class GImage {
public:
    virtual ~GImage();
};
}

// INFERRED: no class header was available, so the compiler-generated deleting
// destructor cannot be emitted from a class definition. This is written
// explicitly as a __thiscall-compatible __fastcall helper that follows the
// disassembly: destroy the object, then delete it if bit 0 of the flag is set.
extern "C" G3D::GImage* __fastcall fn_0045acc0(G3D::GImage* self, int unusedEdx, unsigned int flags)
{
    self->G3D::GImage::~GImage();
    if (flags & 1) {
        ::operator delete(self);
    }
    return self;
}
