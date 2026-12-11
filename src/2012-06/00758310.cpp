// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /arch:SSE /fp:fast
struct Sig { void notify(const void*); };
struct M { void f(); };
static char g1[4];
struct S : Sig { char pad[0x9c]; M m; char pad2[0x10b]; float v; void set(float x); };
void S::set(float x) { if (!(x == v)) { v = x; notify(g1); m.f(); } }

