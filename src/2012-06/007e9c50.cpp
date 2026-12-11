// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
#include <new>
extern char vt0[];
struct Pair { void* a; int b; };
bool pred(Pair*);
struct H { void* vt; int pad; Pair f; void init(void* a, int b); };
void H::init(void* a, int b) {
    if (a) {
        Pair p; p.a = a; p.b = b;
        if (!pred(&p)) new (&f) Pair(p);
        vt = vt0;
    } else vt = 0;
}

