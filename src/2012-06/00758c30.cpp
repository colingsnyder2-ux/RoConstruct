// from server: 100% by Xemicl
// roc-cl: 50727
// roc-flags: /O2 /GS- /EHsc /MD
struct Base { Base(const Base&); char p[0x24]; };
struct V3 { float x, y, z; };
struct CF : Base { V3 t; CF(const CF& o) : Base(o), t(o.t) {} };
struct Owner { const CF* frame(); };
struct S {
    CF f();
};
CF S::f()
{
    Owner* o = *(Owner**)((char*)this - 0x12c);
    return *o->frame();
}
