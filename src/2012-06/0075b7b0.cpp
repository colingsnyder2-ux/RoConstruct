// from server: 98% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
extern "C" long __cdecl _InterlockedIncrement(volatile long*);
#pragma intrinsic(_InterlockedIncrement)
struct Cnt { void* vt; long weak; long use; };

struct SP { int* p; Cnt* pn; SP(const SP& o) : p(o.p), pn(o.pn) { if (pn) _InterlockedIncrement(&pn->use); } ~SP(); };
struct B { void (*fn)(SP, int, int); SP sp; void operator()(int a, int c) { fn(sp, a, c); } };
void f(B* b, int a, int c) { (*b)(a, c); }

