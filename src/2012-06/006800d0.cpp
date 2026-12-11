// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Pad { char p[0x1c]; };
struct Base { int q; };
struct Der : Pad, Base { int m(); };
struct Out { __declspec(dllimport) void set(int); };
struct S { char pad[8]; int (Der::*pm)(); Out* f(Out* out, Base* p); };
Out* S::f(Out* out, Base* p) { volatile int z = 0; Der* d = static_cast<Der*>(p); out->set((d->*pm)()); return out; }

