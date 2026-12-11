// from server: 100% by Xemicl
// roc-cl: 50727
// roc-flags: /O2 /GS- /EHsc /MD
struct Node { Node* next; Node* prev; };
struct It { Node* n; };
struct L {
    int pad;
    Node* head;
    int size;
    void erase(It* out, It f, It l);
};
void f(L* p)
{
    if (p) {
        It it;
        It a = { p->head->next };
        It b = { p->head };
        p->erase(&it, a, b);
        operator delete(p->head);
        p->head = 0;
        p->size = 0;
        operator delete(p);
    }
}

