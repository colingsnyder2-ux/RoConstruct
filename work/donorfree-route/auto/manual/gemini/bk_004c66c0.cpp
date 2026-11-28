// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: tree iterator increment (in-order successor) over nodes whose
// first word is a parent pointer with a flag in the low bit.
#include <stddef.h>

struct TreeNode {
    unsigned int parentAndFlag; // +0: parent pointer, low bit used as a flag
    TreeNode*    left;          // +4
    TreeNode*    right;         // +8
};

extern "C" void fn_004c66c0(TreeNode** it)
{
    TreeNode* n = *it;
    if (n->right != 0) {
        *it = (*it)->right;
        if ((*it)->left != 0) {
            do {
                *it = (*it)->left;
            } while ((*it)->left != 0);
        }
        return;
    }
    TreeNode* p = (TreeNode*)(n->parentAndFlag & 0xfffffffeu);
    if (n == p->right) {
        do {
            *it = p;
            p = (TreeNode*)(p->parentAndFlag & 0xfffffffeu);
        } while (*it == p->right);
    }
    if ((*it)->right != p)
        *it = p;
}
