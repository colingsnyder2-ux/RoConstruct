// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct T12 { int a, b, c, d; };
struct Obj { virtual void v0(); virtual void v1(); virtual T12 get(int a); };
struct Out;
void setv(Out*, T12*);
struct S { char pad[0x28]; Obj* o; Out* f(Out* out, int a); };
Out* S::f(Out* out, int a) { volatile int z = 0; T12 t = o->get(a); setv(out, &t); return out; }

