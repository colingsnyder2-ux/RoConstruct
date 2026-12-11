// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
#include <stdio.h>
struct S {
    const char *dflt;
    int val;
    char buf[100];
    char *f(const char *fmt);
};
char *S::f(const char *fmt)
{
    if (!fmt) fmt = dflt;
    _snprintf(buf, 100, fmt, val);
    return buf;
}
