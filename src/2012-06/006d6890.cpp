// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
#include <new>
struct VT { void (__cdecl *mgr)(const void*, void*, int); };
struct F { VT* vt; char pad[4]; char buf[0x18]; int x, y;
    F(const F& o) { vt = 0; if (o.vt) { vt = o.vt; o.vt->mgr(o.buf, buf, 0); } x = o.x; y = o.y; } };
void cp(F* dst, const F& src) { void* p = dst; ::new (p) F(src); }


