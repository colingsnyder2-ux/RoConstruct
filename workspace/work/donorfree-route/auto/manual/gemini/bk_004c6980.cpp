// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS

// INFERRED: red-black style tree node with parent pointer and color in bit 0 of word 0.
struct RbNode {
    unsigned int parentColor; // parent pointer | color bit
    RbNode* left;
    RbNode* right;
};

// INFERRED: rebalance helper called after insertion; caller cleans the 2 stack args.
extern "C" int fn_004c6870(RbNode* node, RbNode* header);

extern "C" void fn_004c6980(RbNode* node, int goRight, RbNode* parent, RbNode* header)
{
    if (goRight == 0) {
        parent->left = node;
        if (parent == header) {
            header->parentColor = (header->parentColor & 1) | (unsigned int)node;
            header->right = node;
        } else if (parent == header->left) {
            header->left = node;
        }
    } else {
        parent->right = node;
        if (parent == header->right) {
            header->right = node;
        }
    }
    node->parentColor = (node->parentColor & 1) | (unsigned int)parent;
    node->left = 0;
    node->right = 0;
    fn_004c6870(node, header);
}
