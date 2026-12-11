// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct __declspec(dllimport) String { String(const char*); String(const String&); ~String(); char d[28]; };
struct S {
    void g(int, String);
    void f(int a);
};
void S::f(int a)
{
    g(a, String(""));
}

