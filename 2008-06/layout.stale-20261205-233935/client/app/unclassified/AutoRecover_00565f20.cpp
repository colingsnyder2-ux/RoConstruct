// =============================================================================
// AutoRecover_00565f20.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00565f20.cpp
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

// INFERRED: the target is a compiler-generated adjustor thunk (this -= 20, then jump to the
// INFERRED: the layout of Instance and its bases is a guess from the adjustor offset alone.
// INFERRED: the template's third parameter is a pointer to a const char* const, which matches

namespace RBX
{

extern const char* const sTeam;

// INFERRED: primary base, 20 bytes (vptr + 16 bytes of data)
class InstancePrimary {
public:
    InstancePrimary() {}
    virtual void primaryVirtual() {}
    int data[4];
};

// INFERRED: secondary base at offset 20 with a virtual destructor
class InstanceSecondary {
public:
    InstanceSecondary() {}
    virtual ~InstanceSecondary() {}
};

class Instance : public InstancePrimary, public InstanceSecondary {
public:
    Instance() {}
    virtual ~Instance() {}
};

class Team;

template<class Derived, class Base, const char* const* Name>
class DescribedCreatable : public Base {
public:
    DescribedCreatable() {}
    virtual ~DescribedCreatable() {}
};

template class DescribedCreatable<Team, Instance, &sTeam>;

} // namespace RBX
