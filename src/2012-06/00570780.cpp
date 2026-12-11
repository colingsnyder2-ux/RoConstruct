// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
#include <new>
struct B { B(const B&); char d[0x24]; };
struct M { int a, b, c; };
struct T : B { M m; T(const T& o) : B(o), m(o.m) {} };
void construct(const T& v, T* p) { void* q = p; ::new(q) T(v); }

