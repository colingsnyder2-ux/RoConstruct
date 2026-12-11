// =============================================================================
// AutoRecover_0068df50.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/rbxogre/AddrRange_0068c000-0068dfff.cpp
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

// INFERRED: red-black tree left rotate (MSVC std::_Tree::_Lrotate); node layout left,parent,right,color,isnil
struct TreeNode {
	TreeNode* left;
	TreeNode* parent;
	TreeNode* right;
	char pad[0x38 - 3 * sizeof(TreeNode*)]; // INFERRED: key/value payload before color; isnil at 0x39 per binary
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
