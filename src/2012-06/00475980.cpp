// from server: 79% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct Node { Node* next; Node* prev; int v; };
struct It { Node* p; };
struct L {
    int proxy; Node* head; unsigned size;
    void erase(It* out, Node* first, Node* last);
};
struct A { virtual void f(); L l; ~A(); };
A::~A(){ L* q = &l; It o; q->erase(&o, q->head->next, q->head); operator delete(q->head); q->head = 0; q->size = 0; }
