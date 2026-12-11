// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Target { void call(void* p, int id, float f); };
struct S {
    char pad[8];
    char* sp;
    Target* t;
    void f(int id, float v);
};
void S::f(int id, float v)
{
    t->call(sp ? sp + 0x1c : 0, id, v);
}
