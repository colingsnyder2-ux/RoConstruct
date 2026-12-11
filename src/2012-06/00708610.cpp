// from server: 100% by Xemicl
// roc-cl: 50727
// roc-flags: /O2 /GS- /EHsc /MD
struct L { L(); ~L(); char d[0x2c]; };
struct S {
    void g(int a, int b, L* l, bool f);
    void f(int a, int b);
};
void S::f(int a, int b)
{
    L l;
    g(a, b, &l, true);
}
