// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct IUnk {
    virtual long __stdcall QueryInterface(void*, void**) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};
struct A { virtual void a(); int x; int y; };
struct D : A, IUnk {};
struct S
{
    virtual ~S();
    int unknown4;
    D* owner;
};
S::~S()
{
    owner->Release();
}