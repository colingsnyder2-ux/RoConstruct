// =============================================================================
// AutoRecover_007fbdd0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007fbdd0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

namespace RBX
{

// INFERRED: base type owning a heap buffer at +0x18
struct PropBase {
    char pad[0x14];
    char* owned;
    virtual void f() {}
    virtual ~PropBase() {
        delete owned;
    }
};

// INFERRED: derived type; its vptr is reset to the base vtable after the base body
struct PropTest3 : public PropBase {
    virtual ~PropTest3() {}
};

static PropTest3 prop_Test3;

}
