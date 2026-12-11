// from server: 100% by Xemicl
// roc-cl: 50727
// roc-flags: /O2 /GS- /EHsc /MD
struct __declspec(dllimport) String { String(); ~String(); char d[28]; };
struct __declspec(dllimport) String2 { String2(); ~String2(); char d[28]; };
struct M { M(); ~M(); char d[8]; };
struct S {
    int x;
    String a;
    String2 b;
    M c;
    S();
};
S::S() : x(0) {}
