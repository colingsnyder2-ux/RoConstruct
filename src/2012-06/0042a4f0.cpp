// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GS- /EHsc /MD
struct N {
    char pad[0x38];
    N* parent;
    bool f(N* p);
};
bool N::f(N* p)
{
    N* n = parent;
    while (p != n) {
        if (!n) return false;
        n = n->parent;
    }
    return true;
}

