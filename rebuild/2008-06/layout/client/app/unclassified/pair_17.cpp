// =============================================================================
// AutoRecover_00540370.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00540370.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: object at +8 is a G3D::ReferenceCountedPointer<VertexAndPixelShader>; the callee is its private zeroPointer(), called directly on this+8.
struct fn_00540370_Object {
    char pad[8];
};

extern "C" void __fastcall fn_00502a70(void* self, int unusedEdx);

extern "C" void __fastcall fn_00540370(fn_00540370_Object* self, int unusedEdx)
{
    fn_00502a70((char*)self + 8, 0);
}
