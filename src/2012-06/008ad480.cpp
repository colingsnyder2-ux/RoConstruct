// from server: 78% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct X { char p[0x88]; int v; bool b; }; struct C { char p[0x280]; int v; bool f(const X& x) const; };
bool C::f(const X& x) const { if (x.b) return false; return v != x.v; }
