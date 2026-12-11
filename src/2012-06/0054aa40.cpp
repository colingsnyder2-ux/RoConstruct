// from server: 100% by Xemicl
// roc-cl: 50727
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct __declspec(dllimport) String { String(const String&); ~String(); char d[28]; };
struct __declspec(dllimport) String2 { String2(const String2&); ~String2(); char d[28]; };
struct __declspec(dllimport) String3 { String3(const String3&); ~String3(); char d[28]; };
struct S;
void g(S *);
struct S {
    void f(int x, String a, String2 b, String3 c);
};
void S::f(int x, String a, String2 b, String3 c)
{
    g(this);
}
