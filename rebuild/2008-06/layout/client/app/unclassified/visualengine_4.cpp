// =============================================================================
// AutoRecover_00678830.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00678830.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <string>

// INFERRED: red-black tree node layout of a std::map<std::string, T> (MSVC 2008 release).
struct MapNode {
    MapNode*    left;      // +0x00
    MapNode*    parent;    // +0x04
    MapNode*    right;     // +0x08
    std::string key;       // +0x0c
    char        pad[0x7d - 0x0c - sizeof(std::string)];
    char        isnil;     // +0x7d
};

// INFERRED: owner class holds the map's head node pointer at +0x18
struct MapOwner {
    char     pad[0x18];
    MapNode* head;
};

// lower_bound on a string-keyed map; returns head node if not found
extern "C" MapNode* __fastcall fn_00678830(MapOwner* self, int unusedEdx, const std::string& key)
{
    MapNode* result = self->head;
    MapNode* node = result->parent;
    while (!node->isnil) {
        if (node->key < key) {
            node = node->right;
        } else {
            result = node;
            node = node->left;
        }
    }
    return result;
}
