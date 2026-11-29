// =============================================================================
// AutoRecover_005a2ca0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005a2ca0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: no Workspace header was available, so the class layout is rebuilt here so that
// MSVC generates this thunk itself.
// The layout is a 20-byte primary base (vptr + 16 bytes) followed by a secondary
// polymorphic base at offset 0x14.
// Workspace overrides the virtual destructor. That makes the compiler emit, in the secondary
// vtable, the `vector deleting destructor'`adjustor{20}' thunk
// (sub ecx,14h / jmp to the primary deleting destructor).
namespace RBX
{

// INFERRED: placeholder base types; the real bases are unknown.
struct WorkspacePrimaryBase {
    virtual ~WorkspacePrimaryBase() {}
    int pad[4];
};

struct WorkspaceSecondaryBase {
    virtual ~WorkspaceSecondaryBase() {}
};

class Workspace : public WorkspacePrimaryBase, public WorkspaceSecondaryBase {
public:
    Workspace();
    virtual ~Workspace();
};

// Defining the constructor and destructor forces the vtable and its thunks to be emitted.
Workspace::Workspace() {}
Workspace::~Workspace() {}

}
