// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
#include <new>
struct VT { void (__cdecl *m)(const void*, void*, int); };
struct T {
    const VT* vt; int pad; char buf[0x18]; float x;
    T(const T& o) : vt(0) { if (o.vt) { vt = o.vt; o.vt->m(o.buf, buf, 0); } x = o.x; }
};
void construct(T* p, const T& v) { void* q = p; ::new(q) T(v); }
