// from server: 100% by Xemicl
// roc-cl: 50727
// roc-flags: /O2 /Ob2 /Oi /Ot /Oy /GF /GS- /EHsc /MT
struct S24 { S24(const S24&); ~S24(); char d[0x18]; };
struct K1 { int a; };
struct K2 { int b; };
struct C : K1, K2 { void fn(S24 s, int x); };
typedef void (C::*PMF)(S24, int);
struct H {
    PMF pmf;
    void f(C* obj, S24 s, int x);
};
void H::f(C* obj, S24 s, int x)
{
    (obj->*pmf)(s, x);
}
