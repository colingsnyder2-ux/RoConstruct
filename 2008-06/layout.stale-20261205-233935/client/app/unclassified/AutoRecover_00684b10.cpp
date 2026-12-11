// =============================================================================
// AutoRecover_00684b10.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00684b10.cpp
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

// INFERRED: minimal local types, no authentic headers; best-effort draft, not compiled or diffed.
#include <stdio.h>
#include <string>
#include <exception>

extern "C" int fn_006a0920(int a1);

#include <G3D/BinaryInput.h>   // real G3D 6.09 class: readUInt16 is inline there (no separate function in the exe)

struct FontTexture {
    unsigned int widths[128];   // 0x000
    int cellsX;                 // 0x200
    int cellsY;                 // 0x204
    unsigned int val;           // 0x208
    char texturePtr[8];         // 0x20c Ogre::TexturePtr
    void* pixelBuffer;          // 0x210
};

extern "C" unsigned int __fastcall fn_00509b40(G3D::BinaryInput* self, int unusedEdx);
extern "C" FontTexture* __fastcall fn_00684b10(FontTexture* self, int unusedEdx, void* arg1, G3D::BinaryInput* in)
{
    // INFERRED: body not recoverable without Ogre headers; reads and layout only
    fn_00509b40(in, 0);
    for (int i = 0; i < 128; ++i)
        self->widths[i] = in->readUInt16();
    self->val = in->readUInt16();
    int n = in->readUInt16() / 16;
    self->cellsX = n;
    self->cellsY = n;
    return self;
}
