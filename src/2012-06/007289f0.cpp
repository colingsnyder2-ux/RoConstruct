// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /arch:SSE
struct Sig { void notify(const void*); };
static char g1[4];
struct S : Sig { char pad[0x247]; double v; void set(double x); };
 void S::set(double x) { if (!(x == v)) { v = x; notify(g1); } }

