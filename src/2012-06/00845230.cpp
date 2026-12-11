// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
#include <intrin.h>
struct Obj { virtual void a(); virtual void b(); virtual void c(); int pad; long use; };
void* g_ctx;
char* look(void* x, int one, void* ctx);
int f(void* x) {
    Obj** pp = (Obj**)(look(x, 1, g_ctx) + 8);
    Obj* o = *pp;
    if (o) { if (_InterlockedDecrement(&o->use) == 0) o->c(); }
    return 0;
}
