// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Sig { void fire(); };
struct Base { void setParent(void*); };
struct S : Base {
    char pad0[0x84];
    Sig changed;
    char pad1[0xdd - 0x85];
    bool flag;
    void f(void*);
    bool compute();
};

void S::f(void* arg)
{
    Base::setParent(arg);
    bool r = compute();
    if (r != flag) {
        flag = r;
        changed.fire();
    }
}