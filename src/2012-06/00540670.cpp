// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
extern unsigned char gflag;
void logf(int, const char *, int, int, int);
struct S {
    char pad[0x188];
    unsigned char v;
    void f(unsigned char n);
};
void S::f(unsigned char n)
{
    if (gflag)
        logf(gflag, "Setting should kick. old: %u, new: %u", v, n, 0);
    v = n;
}
