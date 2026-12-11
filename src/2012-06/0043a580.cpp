// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
extern "C" long __cdecl _InterlockedIncrement(volatile long*);
extern "C" long __cdecl _InterlockedExchangeAdd(volatile long*, long);
#pragma intrinsic(_InterlockedIncrement)
#pragma intrinsic(_InterlockedExchangeAdd)
struct Rc { void* vt; volatile long rc; };
struct Ptr { Rc* p; };
Rc* getp(void* x);
Ptr* f(Ptr* out, void* a) { volatile int z=0; Rc* r = getp(&a); out->p = r; if (r) _InterlockedIncrement(&r->rc); return out; }

