// from server: 98% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
#include <string>
struct VT { void* a; void* b; void (__cdecl *copy)(const void*, void*); };
struct U { int a, b; const VT* vt; char buf[8]; };
struct T {
    std::string s; int a, b; const VT* vt; char buf[8];
    T(const std::string& n, const U& o);
};
T::T(const std::string& n, const U& o) : s(n)
{
    a = o.a; b = o.b; vt = 0;
    if (o.vt) o.vt->copy(o.buf, buf);
    vt = o.vt;
}

