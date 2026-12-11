// =============================================================================
// AutoRecover_0068fff0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0068fff0.cpp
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

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char color;
    char isnil;
};

extern "C" int __fastcall fn_0068fff0(void* self, int unusedEdx, int a1);

// INFERRED: std::_Tree::_Erase style recursive node destruction
extern "C" int __fastcall fn_0068fff0(void* self, int unusedEdx, int a1)
{
    TreeNode* node = (TreeNode*)a1;
    while (!node->isnil) {
        fn_0068fff0(self, 0, (int)node->right);
        TreeNode* next = node->left;
        ::operator delete(node);
        node = next;
    }
    return 0;
}
