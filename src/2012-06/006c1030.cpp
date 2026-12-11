// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct G { virtual void a(); virtual void b(); virtual int get(void *); };
struct Var { int pad; int type; int val; void clear(); };
struct Out { char pad[0x10]; Var v; };
struct S {
    char pad[0x28];
    G *g;
    void f(void *a, Out *o);
};
void S::f(void *a, Out *o)
{
    int r = g->get(a);
    Var *p = &o->v;
    p->clear();
    p->val = r;
    p->type = 5;
}

