// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct X { char d[0x1c]; ~X(); };
struct Base { char pad[8]; X x; char tail[0xc]; Base(const Base&); };
struct Derived : Base { int extra; };
struct C { int p; C* f(Derived d); void g(Base b); };
C* C::f(Derived d) { p = 0; g(d); return this; }
