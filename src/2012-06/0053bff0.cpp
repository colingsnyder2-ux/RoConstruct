// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Sig { void notify(const void*); };
static char g1[4], g2[4];
struct S : Sig {
    char pad[0x173];
    int v;
    void set(int x);
};
void S::set(int x) {
    if (v != x) {
        v = x;
        notify(g1);
        notify(g2);
    }
}