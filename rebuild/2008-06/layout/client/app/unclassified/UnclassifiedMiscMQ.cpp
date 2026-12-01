// =============================================================================
// AutoRecover_004dc590.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004dc590.cpp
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

// INFERRED: std::map<Key,...> lower_bound over an MSVC red-black tree; layout from the disassembly.
struct Key {
    float x, y, z;
    unsigned int a;
    int b;
};

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    Key key;
    char pad[0x35 - 0x24];
    char isnil;
};

struct Tree {
    char pad[0x18];
    TreeNode* head;
};

static inline bool nodeLess(const Key& n, const Key& k)
{
    if (n.x < k.x) return true;
    if (k.x < n.x) return false;
    if (n.y < k.y) return true;
    if (k.y < n.y) return false;
    if (n.z < k.z) return true;
    if (k.z < n.z) return false;
    if (n.a < k.a) return true;
    if (n.a > k.a) return false;
    return n.b < k.b;
}

extern "C" TreeNode* __fastcall fn_004dc590(Tree* self, int unusedEdx, const Key* key)
{
    TreeNode* result = self->head;
    TreeNode* node = result->parent;
    while (!node->isnil) {
        if (nodeLess(node->key, *key)) {
            node = node->right;
        } else {
            result = node;
            node = node->left;
        }
    }
    return result;
}
