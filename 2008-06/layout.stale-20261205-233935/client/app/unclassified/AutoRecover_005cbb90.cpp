// =============================================================================
// AutoRecover_005cbb90.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005cbb90.cpp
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

// INFERRED: no class header for RBX::ControllerService was available, so the

namespace RBX
{

// INFERRED: the primary base is 16 bytes (vptr plus 12 bytes of data), which
// puts the secondary base at offset 16 as the adjustor{16} name implies.
struct PrimaryBase {
    PrimaryBase();
    virtual ~PrimaryBase();
    int pad[3];
};

// INFERRED: secondary base with a virtual destructor, at offset 16.
struct SecondaryBase {
    SecondaryBase();
    virtual ~SecondaryBase();
};

class ControllerService : public PrimaryBase, public SecondaryBase {
public:
    ControllerService();
    virtual ~ControllerService() {}
    int member;
};

// Defining the constructor makes the compiler emit the vtables, the vector
// deleting destructor, and the adjustor{16} thunk for the secondary vtable.
ControllerService::ControllerService()
    : member(0)
{
}

} // namespace RBX
