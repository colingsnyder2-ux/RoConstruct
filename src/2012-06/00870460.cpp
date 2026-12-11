// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
#include <intrin.h>
struct Cnt { virtual void v0(); virtual void v1(); virtual void dispose(); int pad; long use; void release() { if (_InterlockedDecrement(&use) == 0) dispose(); } };
struct SP2 { void* px; Cnt* pn; ~SP2() { if (pn) pn->release(); } };
struct M { void (__cdecl *mgr)(void*, void*, int); };
struct Fn { M* vt; int pad; char buf[8]; ~Fn() { if (vt) { char* b = buf; void (__cdecl *m)(void*, void*, int) = vt->mgr; if (m) m(b, b, 2); vt = 0; } } };
struct X { SP2 s; char pad[8]; Fn f; ~X(); };
X::~X() {}
