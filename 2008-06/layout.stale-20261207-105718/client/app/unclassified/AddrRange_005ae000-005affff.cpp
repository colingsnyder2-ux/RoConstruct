// =============================================================================
// AutoRecover_005ae6e0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AddrRange_005ae000-005affff.cpp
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

// INFERRED: no class header was provided, so this is a minimal model of the layout.

namespace RBX
{

// INFERRED: primary base occupying 0x14 bytes (vptr + 16 bytes of data)
struct ScriptContextPrimaryBase {
    char data[16];
    virtual ~ScriptContextPrimaryBase() {}
};

// INFERRED: secondary base located at offset 0x14 with a virtual destructor
struct ScriptContextSecondaryBase {
    virtual ~ScriptContextSecondaryBase() {}
};

class ScriptContext : public ScriptContextPrimaryBase, public ScriptContextSecondaryBase {
public:
    virtual ~ScriptContext();
};

// Out-of-line destructor references the vftable, causing emission of the
// deleting destructor and its adjustor thunk.
ScriptContext::~ScriptContext()
{
}

} // namespace RBX
