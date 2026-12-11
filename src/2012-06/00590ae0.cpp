// from server: 91% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct Hook;
struct Node { char pad[0x1c]; int key; char pad2[0xc]; Node* dummy; };
struct Hook { int x; Hook* l; Hook* r; };
struct N2 { char pad[0x1c]; int key; char pad2[0x10]; Hook* l; Hook* r; };
inline N2* toN(Hook* h) { return h ? (N2*)((char*)h - 0x2c) : 0; }
N2* find(N2* root, N2* end, int unused, const int* k) {
    N2* res = end;
    N2* n = root;
    while (n) {
        if (n->key >= *k) { res = n; n = toN(n->l); }
        else n = toN(n->r);
    }
    if (res != end && !(*k < res->key)) return res;
    return end;
}


