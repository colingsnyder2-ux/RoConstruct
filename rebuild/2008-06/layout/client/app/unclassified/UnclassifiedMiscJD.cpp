// =============================================================================
// AutoRecover_00540f70.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00540f70.cpp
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

// INFERRED: unknown class; self+4 holds a G3D::Texture*, result is a ReferenceCountedPointer<Texture> built in the caller-supplied slot (ret 4).
struct Texture;
struct RcpTexture { Texture* p; };
struct Holder { int pad; Texture* tex; };

extern "C" RcpTexture* __fastcall fn_004e6030(RcpTexture* self, int unusedEdx, Texture* t);

extern "C" RcpTexture* __fastcall fn_00540f70(Holder* self, int unusedEdx, RcpTexture* out)
{
    int flags = 0;
    fn_004e6030(out, 0, self->tex);
    flags |= 1;
    (void)flags;
    return out;
}
