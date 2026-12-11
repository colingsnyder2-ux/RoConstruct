// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Base
{
    Base(void*, void*);
    virtual void v0();
    char pad[0x28];
};
struct S : Base
{
    int value;
    S(void* a, void* b);
    virtual void v0();
};
S::S(void* a, void* b) : Base(a, b), value(0)
{
}