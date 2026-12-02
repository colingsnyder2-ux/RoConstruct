// =============================================================================
// AutoRecover_004e61e0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004e61e0.cpp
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

// INFERRED: layout from disassembly only: MSVC std::map-style red-black tree, lower_bound with (int at +0x18, then address) ordering.
struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char value[12];
    int key;
    char pad[5];
    char isnil;
};
struct TreeHead { int unused; TreeNode* head; };
struct TreeKey { char pad[0xc]; int key; };
struct TreeOwner { char pad[0x18]; TreeHead* tree; };

extern "C" TreeNode* __fastcall fn_004e61e0(TreeOwner* self, int unusedEdx, TreeKey* arg)
{
    TreeNode* result = (TreeNode*)self->tree;
    TreeNode* node = result->parent;
    while (!node->isnil) {
        if (node->key < arg->key ||
            (node->key == arg->key && (void*)node->value < (void*)arg)) {
            node = node->right;
        } else {
            result = node;
            node = node->left;
        }
    }
    return result;
}
