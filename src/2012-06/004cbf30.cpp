// from server: 100% by Xemicl
// roc-cl: 50727
// roc-flags: /O2 /GS- /EHsc /MD
struct Node {
    Node* l;
    Node* p;
    Node* r;
    char val[0x2c];
    char color;
    char isnil;
};
struct SP { void* px; void* pn; };
struct Tree {
    int comp;
    Node* head;
    int size;
    Node* buy();
    SP& op(const void* key);
    Tree()
    {
        head = buy();
        head->isnil = 1;
        head->p = head;
        head->l = head;
        head->r = head;
        size = 0;
    }
    ~Tree();
};
__declspec(dllimport) extern int g_imp;
struct C {
    Tree m;
    C();
};
C::C()
{
    SP& s = m.op(&g_imp);
    s.px = 0;
    s.pn = 0;
}
