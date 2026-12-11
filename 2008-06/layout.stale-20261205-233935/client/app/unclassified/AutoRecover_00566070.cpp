// =============================================================================
// AutoRecover_00566070.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00566070.cpp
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
// adjustor{20} thunk for Team's vector deleting destructor. Its code is just
// "sub ecx,0x14 ; jmp <real deleting dtor>". A thunk cannot be written directly
// in C++, so this file declares a minimal layout with a polymorphic secondary
// base at offset 20 (0x14) and defines Team's virtual destructor. The compiler
// then emits the thunk when it builds the vftable for that secondary base.

namespace RBX
{

// INFERRED: primary base occupying 20 bytes (vptr + 16 bytes of data)
struct TeamPrimaryBase {
    virtual ~TeamPrimaryBase() {}
    int pad[4];
};

// INFERRED: secondary base with a virtual destructor, located at offset 20
struct TeamSecondaryBase {
    virtual ~TeamSecondaryBase() {}
};

class Team : public TeamPrimaryBase, public TeamSecondaryBase {
public:
    virtual ~Team();
};

Team::~Team() {}

} // namespace RBX
