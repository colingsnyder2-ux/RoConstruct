// from server: 87% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct C { char p[0x94]; int a; char q[0x20]; bool b; char r[3]; bool c; bool f(); }; bool C::f() { if (a) return true; return b && c; }
