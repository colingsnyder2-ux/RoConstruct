// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct S {
    int a, b, c, d;
    unsigned short lo; unsigned short hi;
    S();
};
S::S() : a(0), b(0), c(0), d(0)
{
    *(unsigned short *)this = 2;
    hi = 0xffff;
    lo = 0;
}
