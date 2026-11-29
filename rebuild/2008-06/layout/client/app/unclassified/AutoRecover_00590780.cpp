// =============================================================================
// AutoRecover_00590780.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00590780.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: no headers were provided, so the class layout below is a minimal stand-in.

namespace RBX
{

// Declaration only: defined as char sWorkspace[] = "Workspace" in NativeWorkspaceClassNames.cpp (odrdiff: 4 vs 47 B).
extern char* sWorkspace;

// INFERRED: primary base of 20 bytes (vptr + 16 bytes of data) placing the second base at +20
class InstanceBase {
public:
    int data[4];
    InstanceBase() {}
    virtual ~InstanceBase() {}
    virtual void primaryVirtual() {}
};

// INFERRED: secondary polymorphic base with a virtual destructor
class RootInstance {
public:
    int rootData;
    RootInstance() : rootData(0) {}
    virtual ~RootInstance() {}
};

template<class Product, char** Name>
class NonFactoryProduct : public InstanceBase, public Product {
public:
    NonFactoryProduct() {}
    virtual ~NonFactoryProduct() {}
};

// Explicit instantiation emits the vtables, the vector deleting destructor, and the
// `adjustor{20}' thunk for the RootInstance subobject.
template class NonFactoryProduct<RootInstance, &sWorkspace>;

}
