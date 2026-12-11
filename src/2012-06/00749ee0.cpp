// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct A { void h(int); };
struct B { char d[28]; void k(int, int); };
struct S {
    char pad[0x80];
    B b;
    A *a;
    void f(int x, int y);
};
void S::f(int x, int y)
{
    a->h(y);
    b.k(x, y);
}
