// =============================================================================
// AutoRecover_00542910.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00542910.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: local minimal class declaration; real Wml header not available.
namespace Wml
{
template <class Real> class ConvexHull2 {
public:
    class SortedVertex {
    public:
        SortedVertex();
    };
};
}

extern "C" void __fastcall fn_005445b0(void* self, int unusedEdx);

template <>
Wml::ConvexHull2<float>::SortedVertex::SortedVertex()
{
    fn_005445b0(this, 0);
}
