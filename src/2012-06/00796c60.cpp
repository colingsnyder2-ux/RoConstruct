// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct C { char pad[0x30]; int v; };
struct B { char pad[0x108]; C* c; };
struct A { char pad[0x198]; B* b; C* getC() { return b->c; } };
struct S
{
    char pad0[0x224];
    int field224;
    A* find(int, int*);
    int f();
};
static inline C* getC(A* a) { return a ? a->getC() : 0; }
int S::f()
{
    C* c = getC(find(0, &field224));
    return c ? c->v : 0;
}