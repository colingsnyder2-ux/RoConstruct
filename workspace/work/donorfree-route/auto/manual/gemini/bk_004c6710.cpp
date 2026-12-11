// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS

// INFERRED: compact rbtree node; offset 0 holds a tagged parent pointer
// (low bit is the color), offset 4 the left link, offset 8 the right link.
struct ROCNode {
    unsigned int parentTag;
    ROCNode* left;
    ROCNode* right;
};

static inline ROCNode* roc_parent(const ROCNode* n)
{
    return (ROCNode*)(n->parentTag & 0xfffffffe);
}

static inline bool roc_is_header(const ROCNode* p)
{
    return !(p->parentTag & 1) && roc_parent(roc_parent(p)) == p;
}

// INFERRED: iterator decrement taking a reference to the node pointer
extern "C" void fn_004c6710(ROCNode** it)
{
    ROCNode* p = *it;
    if (roc_is_header(p)) {
        *it = p->right;
        return;
    }
    if (p->left) {
        ROCNode* n = p->left;
        while (n->right)
            n = n->right;
        *it = n;
        return;
    }
    ROCNode* y = roc_parent(p);
    while (*it == y->left) {
        *it = y;
        y = roc_parent(y);
    }
    *it = y;
}
