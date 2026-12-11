// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /arch:SSE
#include <new>
struct V2 { float x, y; V2(const V2& o) : x(o.x), y(o.y) {} };
extern int g;
void* alloc(void* ctx, int n);
void set(void* ctx, int a, int b);
void other(void* ctx, int a);
void f(void* ctx, const V2* p) {
    V2 t(*p);
    new (alloc(ctx, 8)) V2(t);
    set(ctx, -10000, g);
    other(ctx, -2);
}

