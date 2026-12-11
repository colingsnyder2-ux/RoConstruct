// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct Fn { Fn(const Fn&); ~Fn(); char d[0x50]; };
struct W { Fn f; W(const Fn& f_) : f(f_) {} };
struct T {
    void* a;
    int x;
    W w;
    T(void* a_, const Fn& f_) : a(a_), w(f_) {}
};
struct X {
    void f(void* a, int u0, Fn fn, T** out, int u1);
};
void X::f(void* a, int u0, Fn fn, T** out, int u1)
{
    *out = new T(a, fn);
}
