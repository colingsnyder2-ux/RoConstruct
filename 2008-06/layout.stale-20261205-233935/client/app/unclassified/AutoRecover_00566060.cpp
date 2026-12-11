// =============================================================================
// AutoRecover_00566060.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00566060.cpp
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

// INFERRED: no header for RBX::Team was provided. The target is a compiler-generated
// adjustor thunk: "sub ecx,16; jmp Team::`vector deleting destructor'".
// The compiler emits it when Team overrides a virtual destructor of a secondary
// base at offset 16. The bases below are stand-ins for that layout; the real
// members are unknown.
// The bases and ~Team are only declared here. That way the only code emitted is
// the vtable-bound compiler-generated code (ctor, vector deleting dtor, thunk).
namespace RBX
{

// INFERRED: primary base, 16 bytes (vptr + 12 bytes of data).
struct TeamPrimaryBase {
    int pad[3];
    TeamPrimaryBase();
    virtual ~TeamPrimaryBase();
};

// INFERRED: secondary base at offset 16 with a virtual destructor.
struct TeamSecondaryBase {
    TeamSecondaryBase();
    virtual ~TeamSecondaryBase();
};

class Team : public TeamPrimaryBase, public TeamSecondaryBase {
public:
    Team();
    virtual ~Team();   // defined elsewhere (scalar destructor)
};

// Defining the constructor makes the compiler emit the vtable, the
// vector deleting destructor and its adjustor{16} thunk.
Team::Team() {}

} // namespace RBX
