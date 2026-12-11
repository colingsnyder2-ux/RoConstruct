// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: intrusive red-black tree node; parent pointer packed with colour in bit 0.
// INFERRED: the original reloads parentColor on every use, so it is declared volatile here.
struct RbNode {
    volatile unsigned int parentColor; // +0
    RbNode* left;                      // +4
    RbNode* right;                     // +8
};

// INFERRED: rotation of node with its left child; 'head' holds root as its parent link.
extern "C" void fn_004c67f0(RbNode* node, RbNode* head)
{
    RbNode* child = node->left;
    node->left = child->right;
    if (child->right) {
        child->right->parentColor = (child->right->parentColor & 1u) | (unsigned int)node;
    }
    child->parentColor = ((child->parentColor ^ node->parentColor) & 1u) ^ node->parentColor;

    if (node == (RbNode*)(head->parentColor & 0xfffffffeu)) {
        head->parentColor = (head->parentColor & 1u) | (unsigned int)child;
        child->right = node;
        node->parentColor = (node->parentColor & 1u) | (unsigned int)child;
        return;
    }

    RbNode* parent = (RbNode*)(node->parentColor & 0xfffffffeu);
    if (node == parent->right) {
        parent->right = child;
        child->right = node;
        node->parentColor = (node->parentColor & 1u) | (unsigned int)child;
        return;
    }
    parent->left = child;
    child->right = node;
    node->parentColor = (node->parentColor & 1u) | (unsigned int)child;
}
