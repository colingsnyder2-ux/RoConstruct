// =============================================================================
// AutoRecover_005a2cd0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005a2cd0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: no class headers were provided, so the layout is reconstructed.

namespace RBX
{

// INFERRED: primary base, 648 bytes in total (vptr plus 644 bytes of data).
class WorkspacePrimaryBase {
public:
    virtual ~WorkspacePrimaryBase() {}
    char pad[644];
};

// INFERRED: secondary base placed at offset 0x288 (648).
class WorkspaceSecondaryBase {
public:
    virtual ~WorkspaceSecondaryBase() {}
    int field;
};

class Workspace : public WorkspacePrimaryBase, public WorkspaceSecondaryBase {
public:
    Workspace();
    virtual ~Workspace();
    int extra;
};

Workspace::Workspace()
{
    extra = 0;
}

Workspace::~Workspace()
{
}

} // namespace RBX
