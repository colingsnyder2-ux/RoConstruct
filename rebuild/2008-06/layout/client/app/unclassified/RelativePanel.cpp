// =============================================================================
// AutoRecover_00574130.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00574130.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: no class header was available. The target is the compiler-generated

namespace RBX
{

class PanelPrimaryBase {
public:
    virtual ~PanelPrimaryBase();
    int pad0[3];   // INFERRED: 16-byte primary base (vptr + 12 bytes)
};

class PanelSecondaryBase {
public:
    virtual ~PanelSecondaryBase();
    int pad1;
};

class RelativePanel : public PanelPrimaryBase, public PanelSecondaryBase {
public:
    virtual ~RelativePanel();
};

RelativePanel::~RelativePanel()
{
}

} // namespace RBX
