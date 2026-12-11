// from server: 85% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
#include <intrin.h>
__declspec(dllimport) void __stdcall imp(void* p);
struct X { virtual ~X(); };
struct M : X { virtual ~M() {} };
struct Base { char pad[0x10c]; ~Base(); };
struct H { void* p; ~H() { void* q = (void*)_InterlockedExchange((long*)&p, 0); if (q) imp(q); } };
struct D : Base { H h; M m; ~D(); };
D::~D() {}
