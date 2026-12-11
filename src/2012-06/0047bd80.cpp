// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Cb { virtual void a(); virtual bool b(); };
struct Sink { virtual void v0(int x); };
struct S {
    int pad[0x20];
    Cb *cb;
    int g() { Cb *c = cb; if (c != 0 && c->b()) return 1; return 0; }
    void f(Sink *s);
};
void S::f(Sink *s)
{
    s->v0(g());
}
