// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Obj { virtual void v0(); virtual void v1(); virtual int get(int a); };
struct Out;
void setv(Out*, int*);
struct S { char pad[0x28]; Obj* o; Out* f(Out* out, int a); };
 Out* S::f(Out* out, int a) { volatile int z = 0; a = o->get(a); setv(out, &a); return out; }

