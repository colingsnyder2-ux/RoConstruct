// from server: 99% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct __declspec(dllimport) String { String(const String&); ~String(); char d[28]; };
 struct B1 { char p[0x20]; ~B1(); };
struct B2 { char p[0x18]; ~B2(); };
struct B : B1, B2 { ~B(); };
struct D : B { char* a; String* b; ~D() { delete b; delete a; } };
D g;

