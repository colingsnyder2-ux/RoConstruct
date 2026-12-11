// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct String { __declspec(dllimport) String(const char*); __declspec(dllimport) ~String(); int d[7]; };
struct String2 { __declspec(dllimport) String2(const char*); __declspec(dllimport) ~String2(); int d[7]; };
struct S {
    int a; bool b; int c; int d; int e; bool f; String s1; String2 s2;
    S();
};
S::S() : a(1), b(false), c(0x50), d(4), f(true), s1("true"), s2("false")
{
    e = 0;
}
