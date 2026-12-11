// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct A { void h(); };
struct S {
    char pad[0x3c];
    A *a;
    char pad2[8];
    unsigned char flag;
    void g(int, int);
    void h(int);
    void f(int x);
};
void S::f(int x)
{
    flag = 0;
    a->h();
    g(x, 1);
    h(x);
}

