// from server: 100% by Xemicl
// roc-cl: 50727
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
extern char d1[], d2[];
struct P {
    char pad[0x170];
    int v;
    void raise(const void* d);
    void set(int nv);
};
void P::set(int nv)
{
    if (v != nv) {
        v = nv;
        raise(d1);
        raise(d2);
    }
}
