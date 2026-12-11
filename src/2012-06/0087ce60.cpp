// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
extern char gc[]; void thunk(); void reg(void* c, void (*fn)()); void* tid();
struct I { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual bool get(bool b, void* id, void* out); };
bool f(I* o, void** dst) {
    reg(gc, thunk);
    void* v;
    void* id = tid();
    bool r = o->get(true, id, &v);
    if (!r) return r;
    *dst = v;
    return true;
}
