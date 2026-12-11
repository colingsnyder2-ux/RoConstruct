// from server: 90% by Xemicl
// roc-cl: 50727
// roc-flags: /O2 /GS- /EHsc /MD /arch:SSE /fp:fast
struct D { int x; ~D(); };
struct T : D {
    int a4, a8, ac; D d1; int a14, a18, a1c; D d2; int a24, a28, a2c; float f30, f34, f38;
    T(int p); void init(int);
};
T::T(int p) : a4(0), a8(0), ac(0), a14(0), a18(0), a1c(0), a24(0), a28(0), a2c(0), f30(0), f34(0), f38(0)
{
    init(p);
}

