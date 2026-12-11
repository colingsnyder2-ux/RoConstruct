// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct R { int a, b; ~R(); };
R g(void* p, int a, int b);
struct IdSerializer {
    char pad[0x1edc];
    char buf[1];
    R f();
};
R IdSerializer::f()
{
    return g(buf, 0, 0x7c);
}
