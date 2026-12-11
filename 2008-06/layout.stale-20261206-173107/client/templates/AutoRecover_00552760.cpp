// =============================================================================
// AutoRecover_00552760.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00552760.cpp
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

// INFERRED: no Wml headers were provided, so Box2 and Vector2 are declared minimally here.

namespace Wml
{

template <class Real>
struct Vector2 {
    Real m_afTuple[2];
};

template <class Real>
class Box2 {
public:
    const Real* Extents() const;

protected:
    Vector2<Real> m_kCenter;
    Vector2<Real> m_akAxis[2];
    Real m_afExtent[2];
};

template <class Real>
const Real* Box2<Real>::Extents() const
{
    return m_afExtent;
}

template class Box2<double>;

} // namespace Wml
