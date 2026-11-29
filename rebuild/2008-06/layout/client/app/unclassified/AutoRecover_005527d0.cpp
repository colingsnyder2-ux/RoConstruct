// =============================================================================
// AutoRecover_005527d0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005527d0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: no class header was provided, so a minimal G3D::Array<T> declaration is used.
// It exists only so the call mangles to ?resize@?$Array@PBX@G3D@@QAEXH@Z.
// The real definition lives elsewhere in the binary.
namespace G3D
{
    template <class T>
    class Array {
    public:
        void resize(int n);
    private:
        // INFERRED: layout is irrelevant here; the function only forwards to resize(0).
        int m_dummy;
    };
}

// INFERRED: the function is unnamed, so it is exported under the fn_<addr> convention.
// It behaves like Array<const void*>::clear(), i.e. resize(0).
extern "C" void __fastcall fn_005527d0(G3D::Array<const void*>* self, int unusedEdx)
{
    self->resize(0);
}
