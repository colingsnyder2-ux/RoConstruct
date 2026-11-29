// =============================================================================
// AutoRecover_005428f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005428f0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: the disassembly pushes no stack arguments, so the helper is declared
// with no extra arguments, which differs from the inferred 2-arg signature. It is
// probably the default constructor of a Vector2<float> member.
extern "C" int __fastcall fn_005445d0(void* self, int unusedEdx);

namespace Wml
{

template <class Real>
class ConvexHull2 {
public:
    class SortedVertex {
    public:
        SortedVertex();
        // INFERRED: member layout (point plus index); only the first member is initialised by the helper.
        Real m_afTuple[2];
        int m_iIndex;
    };
};

template <class Real>
ConvexHull2<Real>::SortedVertex::SortedVertex()
{
    fn_005445d0(this, 0);
}

template ConvexHull2<float>::SortedVertex::SortedVertex();

} // namespace Wml
