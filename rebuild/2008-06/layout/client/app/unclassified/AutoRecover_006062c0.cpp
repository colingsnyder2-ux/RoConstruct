// =============================================================================
// AutoRecover_006062c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_006062c0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: no class header was available, so both classes below are guesses.
namespace RBX
{

class Connector {
public:
    Connector() {}
    virtual ~Connector() {}
    virtual void step() {}
};

class ContactConnector : public Connector {
public:
    ContactConnector();
    // INFERRED: implicit destructor (virtual via base); the vptr reset folds
    // down to the single store of the base vtable.
    virtual void step();
};

// INFERRED: out-of-line constructor anchors emission of the vtable and of
// ??_EContactConnector@RBX@@UAEPAXI@Z in this unit.
ContactConnector::ContactConnector() {}

void ContactConnector::step() {}

} // namespace RBX
