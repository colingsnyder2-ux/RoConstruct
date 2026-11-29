// =============================================================================
// AutoRecover_0054e3a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0054e3a0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

namespace Wml
{

// INFERRED: no class header was provided. The real layout is unknown, so this
// declares only what the function needs: an int member at offset 0x1c
// (likely the hull's quantity, m_iHQuantity), with padding before it.
template <class Real>
class ConvexHull2 {
public:
    int GetQuantity() const { return m_iHQuantity; }

private:
    char m_pad[0x1c];
    int m_iHQuantity;
};

template int ConvexHull2<float>::GetQuantity() const;

} // namespace Wml
