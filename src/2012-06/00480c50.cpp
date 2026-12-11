// from server: 94% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
extern "C" long __cdecl _InterlockedExchangeAdd(long volatile *, long);
#pragma intrinsic(_InterlockedExchangeAdd)
struct Cnt { int vt; long use; };
struct SP { void *px; Cnt *pn; SP(const SP &o) : px(o.px), pn(o.pn) { if (pn) _InterlockedExchangeAdd(&pn->use, 1); } ~SP(); };
struct Slot { void (*fn)(int, int, SP); SP sp; };
void f(Slot *s, int a, int b)
{
    s->fn(a, b, s->sp);
}
