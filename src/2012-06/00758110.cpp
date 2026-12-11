// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Sig { int x; };
static Sig g;
struct O { char pad[0x116]; bool flag; void set(bool); };
struct P { char pad[0x198]; O* o; void notify(Sig*); void f(bool v); };
void P::f(bool v)
{
    v = !v;
    if (v != o->flag) {
        o->set(v);
        notify(&g);
    }
}
