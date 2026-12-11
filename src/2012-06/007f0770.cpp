// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Inner { virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual bool get(int one, void* h, void** out); };
extern char g_obj[];
void dtor();
void reg(void* obj, void (*fn)());
void* handle();
bool f(Inner* p, void** out)
{
    reg(g_obj, dtor);
    void* h = handle();
    void* r;
    if (!p->get(3, h, &r))
        return false;
    *out = r;
    return true;
}
