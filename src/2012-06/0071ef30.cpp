// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct P0 { virtual ~P0(); };
struct P1 { virtual ~P1(); };
struct B : P0, P1 { char pad[0x30]; virtual ~B(); };
struct M { char d[8]; ~M(); };
struct D : B { M m; ~D(); };
D::~D() {}
