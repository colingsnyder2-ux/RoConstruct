// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
extern bool g_flag;
struct V { void m(int); };
struct S { char pad[0x84]; int* vb; void f(int a); };
void S::f(int a)
{
    if (!g_flag)
        ((V*)((char*)this + 0x84 + *vb))->m(a);
}

