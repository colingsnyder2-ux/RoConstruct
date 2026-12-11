// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct S {
    virtual void v0();
    virtual void v1(int, int, float, float, int, int);
    void f(int a1, float a2, float a3, int a4, int a5);
};
void S::f(int a1, float a2, float a3, int a4, int a5) { v1(0xffff, a1, a2, a3, a4, a5); }
