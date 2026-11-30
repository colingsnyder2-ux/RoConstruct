// =============================================================================
// AutoRecover_0068df50.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0068df50.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: red-black tree left rotate (MSVC std::_Tree::_Lrotate); node layout left,parent,right,color,isnil
struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char color;
    char isnil;
};

struct TreeHead {
    int pad[6];
    TreeNode* head; // +0x18
};

extern "C" void __fastcall fn_0068df50(TreeHead* self, int unusedEdx, TreeNode* x)
{
    TreeNode* y = x->right;
    x->right = y->left;
    if (!y->left->isnil)
        y->left->parent = x;
    y->parent = x->parent;
    if (x == self->head->parent)
        self->head->parent = y;
    else if (x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;
    y->left = x;
    x->parent = y;
}
