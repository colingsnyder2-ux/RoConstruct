// from server: 83% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHa /MD
struct __declspec(dllimport) B { B(); ~B(); char pad[0x20]; };
struct D : B { int a,b,c; int pp; int d; int e; double t; D(); };
D::D() { a=0; b=0; c=0; d=0; e=0; t=0.0; }
