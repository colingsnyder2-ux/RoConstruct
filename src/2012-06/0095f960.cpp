// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct Sub { void m(); };
struct H {
    char pad0[0x1e5];
    bool flag;
    char pad[0x2c4 - 0x1e6];
    Sub sub;
    void setX(bool b);
};
struct B0 { virtual ~B0(); };
struct B1 { virtual void v1(); };
struct D : B0, B1 {
    H* get();
    ~D();
};
D::~D()
{
    get()->setX(false);
    get()->sub.m();
}
