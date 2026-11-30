// =============================================================================
// AutoRecover_00502f40.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00502f40.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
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
