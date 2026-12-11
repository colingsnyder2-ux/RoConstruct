// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct Obj { virtual void a(); virtual void b(); virtual void c(void* out, void* v); };
void copy(void* dst, void* src);
struct D { char pad[0x28]; Obj* o; void* __thiscall f(void* ret, void* v); };
void* __thiscall D::f(void* ret, void* v) {
    volatile int z = 0;
    o->c(&v, v);
    copy(ret, &v);
    return ret;
}
