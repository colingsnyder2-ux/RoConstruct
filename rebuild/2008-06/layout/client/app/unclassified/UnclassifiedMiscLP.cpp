// =============================================================================
// AutoRecover_0068d120.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0068d120.cpp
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

// INFERRED: red-black tree node (std::map-style); _Left is the first field, _Isnil is at offset 0x39.
struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char pad[0x39 - 3 * sizeof(TreeNode*)];
    char isNil;
};

// INFERRED: walks left until the left child is the sentinel; returns the leftmost node (tree minimum).
extern "C" TreeNode* fn_0068d120(TreeNode* node)
{
    TreeNode* next = node->left;
    while (!next->isNil) {
        node = next;
        next = node->left;
    }
    return node;
}
