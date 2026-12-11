// from server: 80% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
extern "C" long __cdecl _InterlockedIncrement(volatile long*);
#pragma intrinsic(_InterlockedIncrement)
struct Cnt { void* vt; volatile long use; };
struct P { char p[0x1c]; };
struct D { int x; };
struct B : P, D { };
struct SrcT { D* px; Cnt* pn; };
struct DstT { B* px; Cnt* pn; };
void f(DstT* out, SrcT* s) { volatile int z=0; out->px = static_cast<B*>(s->px); Cnt* c = s->pn; out->pn = c; if (c) _InterlockedIncrement(&c->use); }

