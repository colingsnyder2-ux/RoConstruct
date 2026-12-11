// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct T { void g1(float, float, float, float); };
struct PadX { char p[0x1c]; };
struct Base { int b; };
struct Der : PadX, Base { };
struct S { char pad[0x2c]; char* base; void g2(Base*, float, float, float, float); void f(Der* n, float x, float y, float z, float w); };
void S::f(Der* n, float x, float y, float z, float w) { ((T*)(base + (int)n))->g1(x, y, z, w); g2(n, x, y, z, w); }

