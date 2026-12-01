// =============================================================================
// AutoRecover_00540630.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00540630.cpp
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

// INFERRED: callee is Ogre::Quaternion(const Radian&, const Vector3&); no native def, declared as fn_ extern.
// INFERRED: self+0xc holds a pointer to the Radian; self itself is the axis Vector3.
struct Fn540630Self {
    int pad[3];
    void* radian; // +0xc
};

extern "C" void* __fastcall fn_005426f0(void* out, int unusedEdx, void* radian, void* axis);

extern "C" void* __fastcall fn_00540630(Fn540630Self* self, int unusedEdx, void* out)
{
    fn_005426f0(out, 0, self->radian, self);
    return out;
}
