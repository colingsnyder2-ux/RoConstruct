// from server: 70% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /D_SECURE_SCL=0
#include <list>
struct E1 { int a; ~E1(); };
struct E2 { int a; ~E2(); };
struct C { std::list<E1> a; std::list<E2> b; ~C(); };
C::~C() {}

