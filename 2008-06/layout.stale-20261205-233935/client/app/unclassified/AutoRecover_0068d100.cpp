// =============================================================================
// AutoRecover_0068d100.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0068d100.cpp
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

// INFERRED: std::map/_Tree node (MSVC 2008 layout: _Left, _Parent, _Right, value..., _Isnil at 0x39).
// The function returns the rightmost node of the subtree rooted at the given node (_Tree::_Max).
struct TreeNode {
    TreeNode* left;    // +0
    TreeNode* parent;  // +4
    TreeNode* right;   // +8
    char      pad[0x39 - 12];
    char      isnil;   // +0x39
};

extern "C" TreeNode* fn_0068d100(TreeNode* node)
{
    while (!node->right->isnil)
        node = node->right;
    return node;
}
