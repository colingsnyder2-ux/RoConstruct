// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast
// STOPGAP local-class-name scalar-deleting destructors / thunks (W1 queue); owner adds aliases.
// The real ~D1/~D2 (00563b40/005b1230) live in other units; a constructor here emits the vftable and deleting dtor.
#include <stdlib.h>
struct D1 { D1() {} virtual ~D1(); void operator delete(void* p) { free(p); } };
D1* make_d1() { return new D1; }
struct D2 { D2() {} virtual ~D2(); void operator delete(void* p) { free(p); } };
D2* make_d2() { return new D2; }
// 006fa530: GetRoutingView-style: call external, return field +0xE4
struct Wnd_006fa530 { char pad[0xe4]; void* m_e4; };
Wnd_006fa530* ext_006fa3b0();
void* f_006fa530() { return ext_006fa3b0()->m_e4; }
