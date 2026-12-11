// from server: 96% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct Node {
    Node* l;
    Node* p;
    Node* r;
    char val[12];
    char color;
    char isnil;
};
struct Tree {
    int comp;
    Node* head;
    int size;
    Node* buy();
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
struct Cnt { void* p; Cnt() : p(0) {} ~Cnt(); };
struct SP { void* px; Cnt pn; SP() : px(0) {} };
struct C {
    SP sp;
    Tree m;
    int x;
    C();
};
C::C() { x = 0; }


