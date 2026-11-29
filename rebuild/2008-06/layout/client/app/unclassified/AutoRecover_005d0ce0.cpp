// =============================================================================
// AutoRecover_005d0ce0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005d0ce0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// Compiler-generated adjustor thunk:
//   sub ecx,0x10 ; jmp <BackpackItem vector deleting destructor>
// INFERRED: primary base is 16 bytes; secondary base with virtual dtor at +16.

namespace RBX
{

struct BackpackItemPrimaryBase {
    virtual ~BackpackItemPrimaryBase() {}
    int pad[3];
};

struct BackpackItemSecondaryBase {
    virtual ~BackpackItemSecondaryBase() {}
    int pad2;
};

class BackpackItem : public BackpackItemPrimaryBase, public BackpackItemSecondaryBase {
public:
    virtual ~BackpackItem();
    int data;
};

BackpackItem::~BackpackItem()
{
}

} // namespace RBX
