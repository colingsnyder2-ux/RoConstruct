// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
#include <stdlib.h>
struct S { char pad[0x1c]; void* a; char p1[4]; void* b; char p2[4]; void* c; };
void f(S* s)
{
    free(s->a); s->a = 0;
    free(s->b); s->b = 0;
    free(s->c); s->c = 0;
}
