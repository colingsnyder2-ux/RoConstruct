// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /MD
struct B { virtual ~B(); };
struct Vec {
    int* b; int* e; int* c;
    ~Vec() { if (b) delete b; b = 0; e = 0; c = 0; }
};
struct D : B {
    char pad[0x11c - 4];
    Vec v;
    D();
};
D::D() { }
