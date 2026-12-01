// =============================================================================
// AutoRecover_00541140.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00541140.cpp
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

// INFERRED: the callee at 0x5428f0 carries the same mangled name as the target, so
// it cannot be declared as a second SortedVertex constructor. It is declared here
// as a C-linkage __fastcall helper, as the fixed naming convention requires.
extern "C" void __fastcall fn_005428f0(void* self, int unusedEdx);

namespace Wml
{

template <class Real>
class ConvexHull2 {
public:
    // INFERRED: member layout is unknown, so only a placeholder is declared.
    class SortedVertex {
    public:
        SortedVertex();
        Real mData[3];
    };
};

template <class Real>
ConvexHull2<Real>::SortedVertex::SortedVertex()
{
    fn_005428f0(this, 0);
}

template class ConvexHull2<float>::SortedVertex;

}
