// =============================================================================
// AutoRecover_0054ac70.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0054ac70.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: the target bytes use the unoptimized frame style (push ebp, local
// INFERRED: no native header for WmlConvexHull3 was shown, so a minimal
#pragma optimize("", off)

namespace Wml
{

template <class Real>
class ConvexHull3 {
public:
    class Triangle {
    public:
        Triangle() : m_iV0(0), m_iV1(0), m_iV2(0) {}
        // INFERRED: destructor is out-of-line in the original (the deleting
        // destructor calls it; the linker folded it with RbxSubMesh::~RbxSubMesh).
        __declspec(noinline) virtual ~Triangle();
        int m_iV0, m_iV1, m_iV2;
    };
};

template <class Real>
ConvexHull3<Real>::Triangle::~Triangle()
{
}

// Explicit instantiation forces emission of the vtable and the
// scalar deleting destructor for ConvexHull3<float>::Triangle.
template class ConvexHull3<float>;
template class ConvexHull3<float>::Triangle;

}
