// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct __declspec(dllimport) String { String(const String&); ~String(); char d[28]; };
struct P0 { virtual ~P0(); };
struct P1 { virtual void f1(); };
struct B : P0, P1 { B(String s); char d[0x10]; };
struct __declspec(novtable) Q0 { virtual void q0(); };
struct __declspec(novtable) Q1 { virtual void q1(); };
struct D : B, Q0, Q1 {
    D(String s);
    virtual ~D();
};
D::D(String s) : B(s) {}


