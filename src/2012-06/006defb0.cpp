// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct Base {
    Base(int a, int b, int c, int d, int e);
    virtual ~Base();
    char pad[0x18];
};
int fn();
struct Mixin {
    int x1c;
    char pad2[0x2c - 0x20];
    int x2c;
    Mixin() : x2c(0) {}
};
struct D : Base, Mixin {
    D(int a, int b, int c, int d, int e);
    virtual void v();
};
D::D(int a, int b, int c, int d, int e) : Base(a, b, c, d, e)
{
    x1c = fn();
}
