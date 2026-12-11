// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Val { union { bool b; int i; }; };
struct Obj { virtual void v0(); virtual void v1(); virtual bool get(Val a); };
struct Out;
void setv(Out*, Val*);
struct S { char pad[0x28]; Obj* o; Out* f(Out* out, Val a); };
 Out* S::f(Out* out, Val a) { volatile int z = 0; a.b = o->get(a); setv(out, &a); return out; }

