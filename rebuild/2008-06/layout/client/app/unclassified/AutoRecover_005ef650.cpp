// =============================================================================
// AutoRecover_005ef650.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005ef650.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: no class header was provided. The target is a compiler-generated

namespace RBX
{

// INFERRED: primary base, 16 bytes (vptr + 12 bytes of data)
class InstancePrimaryBase {
public:
    int pad[3];
    InstancePrimaryBase() {}
    virtual ~InstancePrimaryBase() {}
};

// INFERRED: second base located at offset 16 with a virtual destructor
class InstanceSecondaryBase {
public:
    InstanceSecondaryBase() {}
    virtual ~InstanceSecondaryBase() {}
};

class FaceInstance : public InstancePrimaryBase, public InstanceSecondaryBase {
public:
    int face;
    FaceInstance();
    virtual ~FaceInstance();
};

FaceInstance::FaceInstance()
    : face(0)
{
}

FaceInstance::~FaceInstance()
{
}

} // namespace RBX
