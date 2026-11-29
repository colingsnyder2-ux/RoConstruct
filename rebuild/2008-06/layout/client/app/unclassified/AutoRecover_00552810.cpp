// =============================================================================
// AutoRecover_00552810.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00552810.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: the G3D header path is not shown, so only the minimal declaration needed to
// produce the mangled call ?resize@?$Array@PBX@G3D@@QAEXH@Z is given here.
namespace G3D
{
    template<class T>
    class Array {
    public:
        void resize(int n);
    };
}

// INFERRED: the target takes `this` as a G3D::Array<const void*> and clears it by resizing to 0.
extern "C" void __fastcall fn_00552810(G3D::Array<const void*>* self, int unusedEdx)
{
    self->resize(0);
}
