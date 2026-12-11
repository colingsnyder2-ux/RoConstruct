// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /arch:SSE2 /fp:fast
struct R { float a; int b, c; };
struct S { char pad[0x5c]; float v; R f(int n); };
 R S::f(int n) { R r; if (n > 0) r.a = v; else r.a = 0.0f; r.c = 1; r.b = 1; return r; }

