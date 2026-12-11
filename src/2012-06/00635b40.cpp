// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct __declspec(dllimport) String { String(const String&); ~String(); char d[28]; };
struct __declspec(dllimport) String2 { String2(const String2&); ~String2(); char d[28]; };
struct S {
    int pad;
    String a;
    int pad2;
    int i0, i1, i2, i3;
    String2 b;
    S(const String &x, int p, int q, const String2 &y);
    virtual ~S();
};
S::S(const String &x, int p, int q, const String2 &y) : a(x), i0(-1), i1(-1), i2(p), i3(q), b(y) {}
