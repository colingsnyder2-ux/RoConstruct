// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct Fn { Fn(const Fn&); ~Fn(); char d[0x24]; };
struct W {
    Fn f;
    char c;
    W(const Fn& f_, char c_) : f(f_), c(c_) {}
};
struct Pair {
    void* a;
    W w;
    Pair(void* a_, const Fn& f_, char c_) : a(a_), w(f_, c_) {}
};
struct D {
    int x;
    void init(Pair p, int z);
    D(void* a, Fn f, char c, int u1);
};
D::D(void* a, Fn f, char c, int u1)
{
    init(Pair(a, f, c), 0);
}
