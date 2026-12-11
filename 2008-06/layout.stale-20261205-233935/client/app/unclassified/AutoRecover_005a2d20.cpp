// =============================================================================
// AutoRecover_005a2d20.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005a2d20.cpp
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

// INFERRED: no class header was available. The target is the compiler-generated
// vector-deleting-destructor adjustor thunk: it subtracts 748 from `this`, then
// jumps to the real Workspace vector deleting destructor. A hand-written function
// cannot have that ABI. Instead, this file rebuilds a class layout that makes the
// compiler emit the thunk itself. The layout is a 748-byte primary base plus a
// second polymorphic base at offset 748. Workspace overrides the virtual destructor.
namespace RBX
{

// INFERRED: primary base occupying bytes [0, 748) (vptr + 744 bytes of data)
struct WorkspacePrimaryBase {
    virtual ~WorkspacePrimaryBase() {}
    char pad[744];
};

// INFERRED: secondary polymorphic base at offset 748 (0x2ec)
struct WorkspaceSecondaryBase {
    virtual ~WorkspaceSecondaryBase() {}
    int dummy;
};

class Workspace : public WorkspacePrimaryBase, public WorkspaceSecondaryBase {
public:
    Workspace();
    virtual ~Workspace();
};

Workspace::Workspace()
{
}

Workspace::~Workspace()
{
}

} // namespace RBX

// Forces the vftable (and the adjustor{748} deleting-destructor thunk) to be emitted.
RBX::Workspace* rbx_make_workspace_for_thunk()
{
    return new RBX::Workspace();
}
