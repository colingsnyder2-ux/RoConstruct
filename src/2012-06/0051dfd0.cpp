// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
#include <new>
struct VT { void* a; void* b; void (__cdecl *copy)(const void*, void*); };
struct T {
    int a, b, c; const VT* vt; char buf[8];
    T(const T& o) : a(o.a), b(o.b), c(o.c), vt(0) { if (o.vt) o.vt->copy(o.buf, buf); vt = o.vt; }
};
void construct(T* p, const T& v) { void* q = p; ::new(q) T(v); }
