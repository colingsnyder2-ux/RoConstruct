// =============================================================================
// AutoRecover_005a3330.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005a3330.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: type descriptors 0x92907c (source) / 0x92e15c (target) are unnamed; stand-in polymorphic classes.
struct Node {
    virtual ~Node() {}
    char pad[0x100];   // INFERRED: pad so parent sits at +0x104 (vptr at +0)
    Node* parent;
};
struct FoundNode : Node {};

extern "C" void* __fastcall fn_0045de20(void* self, int unusedEdx);

// INFERRED: walks parent chain to first ancestor castable to FoundNode, returns fn_0045de20(it)
extern "C" void* fn_005a3330(Node* node)
{
    for (; node; node = node->parent) {
        FoundNode* hit = dynamic_cast<FoundNode*>(node);
        if (hit)
            return fn_0045de20(hit, 0);
    }
    return 0;
}
