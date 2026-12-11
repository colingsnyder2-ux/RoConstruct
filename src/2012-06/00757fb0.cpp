// from server: 100% by Xemicl
// roc-cl: 50727
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct X { void* get(); };
struct Y { void set(void* p); };
struct Z { void h(const void* d); };
extern char g_desc[];
struct P {
    char pad[0x80];
    Y y;
    char pad2[0x108 - 0x80 - 1];
    X* x;
    void f();
};
void P::f()
{
    y.set(x->get());
    ((Z*)((char*)this - 0x90))->h(g_desc);
}
