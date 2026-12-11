// from server: 100% by Xemicl
// roc-cl: 50727
// roc-flags: /O2 /GS- /EHsc /MD
struct V { int a, b, c; };
struct S {
    char pad[0x24];
    V v;
    int get();
    void init(int);
    S *f(const V &n);
};
S *S::f(const V &n)
{
    init(get());
    v = n;
    return this;
}
