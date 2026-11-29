// =============================================================================
// AutoRecover_00565f70.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00565f70.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: no headers were provided, so this is a minimal local reconstruction of the class layout.

namespace RBX
{

extern const char* const sTeam;

class Team;

// INFERRED: primary base occupying 16 bytes (vptr + 12 bytes of data); dtor defined elsewhere
struct InstancePrimaryBase {
    virtual ~InstancePrimaryBase();
    int pad[3];
};

// INFERRED: secondary polymorphic base placed at offset 16; dtor defined elsewhere
struct InstanceSecondaryBase {
    virtual ~InstanceSecondaryBase();
};

class Instance : public InstancePrimaryBase, public InstanceSecondaryBase {
public:
    virtual ~Instance();
};

template<class T, class B, const char* const* Name>
class DescribedCreatable : public B {
public:
    virtual ~DescribedCreatable() {}
};

// Explicit instantiation emits the vftables, the vector deleting destructor
// and its adjustor{16} thunk.
template class DescribedCreatable<Team, Instance, &sTeam>;

} // namespace RBX
