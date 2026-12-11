// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct E { void upd(); }; struct N { N* next; N* prev; E* e; }; struct C { char p[0x10]; N* head; void f(int a); };
void C::f(int a) { for (N* n = head->next; n != head; n = n->next) n->e->upd(); }
