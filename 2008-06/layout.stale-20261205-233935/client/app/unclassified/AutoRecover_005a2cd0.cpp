// =============================================================================
// AutoRecover_005a2cd0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005a2cd0.cpp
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
