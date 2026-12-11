// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct A { int v; };
struct Getter { virtual void d0(); virtual void d1(); virtual int get(A* pa, A a); };
struct Sub { void set(int r); };
struct Out { int type; Sub s; };
int typeId();
struct D {
    char pad[0x28];
    Getter* g;
    void f(A a, Out* out);
};
void D::f(A a, Out* out)
{
    int r = g->get(&a, a);
    out->type = typeId();
    out->s.set(r);
}
