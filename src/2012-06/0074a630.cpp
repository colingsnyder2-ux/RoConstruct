// from server: 93% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct Tri { int a, b, c; };
struct Sub { ~Sub(); char d[8]; };
void __cdecl build(Sub* s, Tri t);
struct X {
    int a, b; Sub s;
    __declspec(dllimport) void init();
    X(Tri t, int u);
};
X::X(Tri t, int u) : a(0), b(0)
{
    build(&s, t);
    init();
}


