// =============================================================================
// AutoRecover_005b2e90.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005b2e90.cpp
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

// INFERRED: no class headers were available, so the hierarchy below is a stand-in.

namespace RBX
{

extern const char* const sHat;

class Hat;

// INFERRED: primary polymorphic base, vptr plus 16 bytes of data, so the next base is at offset 20.
struct PrimaryBase {
    virtual ~PrimaryBase() {}
    int pad[4];
};

// INFERRED: secondary polymorphic base at offset 20 with a virtual destructor.
struct SecondaryBase {
    virtual ~SecondaryBase() {}
    int pad2;
};

class Accoutrement : public PrimaryBase, public SecondaryBase {
public:
    Accoutrement() {}
    virtual ~Accoutrement() {}
};

template<class T, class Base, const char* const* Name>
class DescribedCreatable : public Base {
public:
    DescribedCreatable() {}
    virtual ~DescribedCreatable() {}
};

} // namespace RBX

// Explicit instantiation forces emission of the constructor, destructor, vftables and thunk.
template class RBX::DescribedCreatable<RBX::Hat, RBX::Accoutrement, &RBX::sHat>;
