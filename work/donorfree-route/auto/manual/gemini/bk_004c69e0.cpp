// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS

// INFERRED: red-black tree "rebalance for erase" (boost::intrusive compact node style)
// over nodes whose first word packs parent pointer | colour bit (bit0 set = black).
struct RbNode {
    unsigned pc;
    RbNode* left;
    RbNode* right;
};

// Declared cdecl: the disassembly shows the caller cleaning two pushed args.
extern "C" int fn_004c6770(RbNode* node, RbNode* header);   // rotate left
extern "C" int fn_004c67f0(RbNode* node, RbNode* header);   // rotate right

static inline RbNode* P(RbNode* n) { return (RbNode*)(n->pc & 0xfffffffeu); }
static inline void SetP(RbNode* n, RbNode* p) { n->pc = (n->pc & 1u) | (unsigned)p; }
static inline bool Black(RbNode* n) { return (n->pc & 1u) != 0; }

// INFERRED: the original re-reads the header word for the root test and the root
// update (no CSE of the load); modelled with volatile accesses to the header only.
static inline unsigned HRead(RbNode* h) { return *(volatile unsigned*)&h->pc; }
static inline RbNode* HRoot(RbNode* h) { return (RbNode*)(HRead(h) & 0xfffffffeu); }
static inline void HSetRoot(RbNode* h, RbNode* r)
{
    *(volatile unsigned*)&h->pc = (HRead(h) & 1u) | (unsigned)r;
}

extern "C" RbNode* fn_004c69e0(RbNode* z, RbNode* header, RbNode** leftmost, RbNode** rightmost)
{
    RbNode* y = z;
    RbNode* x;
    RbNode* xp;

    if (y->left == 0) {
        x = y->right;
    } else if (y->right == 0) {
        x = y->left;
    } else {
        y = y->right;
        while (y->left != 0)
            y = y->left;
        x = y->right;
    }

    if (y != z) {
        SetP(z->left, y);
        y->left = z->left;
        if (y != z->right) {
            xp = P(y);
            if (x)
                x->pc = ((x->pc ^ y->pc) & 1u) ^ y->pc;
            P(y)->left = x;
            y->right = z->right;
            SetP(z->right, y);
        } else {
            xp = y;
        }
        if (HRoot(header) == z) {
            HSetRoot(header, y);
        } else {
            RbNode* p = P(z);
            if (p->left == z)
                p->left = y;
            else
                p->right = y;
        }
        y->pc = ((y->pc ^ z->pc) & 1u) ^ z->pc;
        // swap colours of y and z
        unsigned yc = y->pc;
        y->pc = (y->pc & 0xfffffffeu) | (z->pc & 1u);
        z->pc = (z->pc & 0xfffffffeu) | (yc & 1u);
        y = z;
    } else {
        xp = P(y);
        if (x)
            x->pc = ((x->pc ^ y->pc) & 1u) ^ y->pc;
        if (HRoot(header) == z) {
            HSetRoot(header, x);
        } else {
            RbNode* p = P(z);
            if (p->left == z)
                p->left = x;
            else
                p->right = x;
        }
        if (*leftmost == z) {
            if (z->right == 0) {
                *leftmost = P(z);
            } else {
                RbNode* m = x;
                while (m->left != 0)
                    m = m->left;
                *leftmost = m;
            }
        }
        if (*rightmost == z) {
            if (z->left == 0) {
                *rightmost = P(z);
            } else {
                RbNode* m = x;
                while (m->right != 0)
                    m = m->right;
                *rightmost = m;
            }
        }
    }

    if (Black(y)) {
        while (x != P(header)) {
            if (x != 0 && !Black(x))
                break;
            if (x == xp->left) {
                RbNode* w = xp->right;
                if (!Black(w)) {
                    w->pc |= 1u;
                    xp->pc &= 0xfffffffeu;
                    fn_004c6770(xp, header);
                    w = xp->right;
                }
                if ((w->left == 0 || Black(w->left)) &&
                    (w->right == 0 || Black(w->right))) {
                    w->pc &= 0xfffffffeu;
                    x = xp;
                    xp = P(xp);
                } else {
                    if (w->right == 0 || Black(w->right)) {
                        if (w->left)
                            w->left->pc |= 1u;
                        w->pc &= 0xfffffffeu;
                        fn_004c67f0(w, header);
                        w = xp->right;
                    }
                    w->pc = (w->pc & 0xfffffffeu) | (xp->pc & 1u);
                    xp->pc |= 1u;
                    if (w->right)
                        w->right->pc |= 1u;
                    fn_004c6770(xp, header);
                    break;
                }
            } else {
                RbNode* w = xp->left;
                if (!Black(w)) {
                    w->pc |= 1u;
                    xp->pc &= 0xfffffffeu;
                    fn_004c67f0(xp, header);
                    w = xp->left;
                }
                if ((w->right == 0 || Black(w->right)) &&
                    (w->left == 0 || Black(w->left))) {
                    w->pc &= 0xfffffffeu;
                    x = xp;
                    xp = P(xp);
                } else {
                    if (w->left == 0 || Black(w->left)) {
                        if (w->right)
                            w->right->pc |= 1u;
                        w->pc &= 0xfffffffeu;
                        fn_004c6770(w, header);
                        w = xp->left;
                    }
                    w->pc = (w->pc & 0xfffffffeu) | (xp->pc & 1u);
                    xp->pc |= 1u;
                    if (w->left)
                        w->left->pc |= 1u;
                    fn_004c67f0(xp, header);
                    break;
                }
            }
        }
        if (x)
            x->pc |= 1u;
    }
    return y;
}
