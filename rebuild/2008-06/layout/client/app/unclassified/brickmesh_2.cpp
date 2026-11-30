// =============================================================================
// AutoRecover_004dc4e0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004dc4e0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: callee 0x598fa0 is ReferenceCountedPointer<Texture>::setPointer (thiscall, 1 arg, ret void).
// Target is a thiscall wrapper that forwards its arg and returns this.
struct FakeTexturePtr;

extern "C" void __fastcall fn_00598fa0(FakeTexturePtr* self, int unusedEdx, void* tex);

extern "C" FakeTexturePtr* __fastcall fn_004dc4e0(FakeTexturePtr* self, int unusedEdx, void* tex)
{
    fn_00598fa0(self, 0, tex);
    return self;
}
