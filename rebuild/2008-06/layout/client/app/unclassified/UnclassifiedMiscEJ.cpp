// =============================================================================
// AutoRecover_00552720.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00552720.cpp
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

// INFERRED: opaque G3D::ReferenceCountedPointer<Texture>; layout is one pointer.
struct TexPtr { void* p; };
struct TexOwner { char pad[0x2c]; TexPtr tex; };

extern "C" TexPtr* __fastcall fn_004f0820(TexPtr* self, int unusedEdx, const TexPtr* src);

// Returns a copy of the texture pointer at +0x2c through a hidden return slot.
extern "C" TexPtr* __fastcall fn_00552720(TexOwner* self, int unusedEdx, TexPtr* out)
{
    fn_004f0820(out, 0, &self->tex);
    return out;
}
