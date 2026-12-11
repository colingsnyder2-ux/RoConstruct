// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct T { int a; };
struct S {
    int pad;
    T *b, *e, *c;
    void f();
};
void destroy(T *, T *, S *);
void S::f()
{
    if (b) {
        destroy(b, e, this);
        operator delete(b);
    }
    b = 0;
    e = 0;
    c = 0;
}
