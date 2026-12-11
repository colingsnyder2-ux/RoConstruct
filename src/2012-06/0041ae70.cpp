// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct Obj { virtual long __stdcall a(); virtual unsigned long __stdcall addref(); };
struct V {
    short t; short r1, r2, r3;
    Obj *p;
    V(Obj *o);
};
V::V(Obj *o)
{
    t = 9;
    p = o;
    if (o) o->addref();
}
