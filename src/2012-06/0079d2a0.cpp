// from server: 100% by Xemicl
// roc-cl: 50727
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /arch:SSE /fp:fast
extern char g_d[];
struct Sub { void f(float x); };
struct H {
    char pad[0x1dc];
    float a;
    float b;
    char pad2[0x2c0 - 0x1e4];
    Sub sub;
    void raise(const void* d);
    void set(float v);
};
void H::set(float v)
{
    if (b != v) {
        b = v;
        raise(g_d);
        sub.f(a);
    }
}
