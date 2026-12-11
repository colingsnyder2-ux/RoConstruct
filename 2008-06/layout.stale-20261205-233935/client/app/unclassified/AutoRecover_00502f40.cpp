// =============================================================================
// AutoRecover_00502f40.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00502f40.cpp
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

// INFERRED: G3D::Array<G3D::Vector3>::resize(int, bool) (__thiscall, 2 stack args).
extern "C" void __fastcall fn_005025c0(void* self, int unusedEdx, int newSize, bool shrinkToFit);

// INFERRED: G3D::Array<G3D::Vector3>::fastClear() (__thiscall, 0 stack args).
extern "C" void __fastcall fn_00502f40(void* self, int unusedEdx)
{
    fn_005025c0(self, unusedEdx, 0, false);
}
