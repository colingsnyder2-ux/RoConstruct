// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
extern unsigned char gl;
void logf(int lvl, const char* fmt, ...);
struct P0 { virtual void a(); };
struct P1 { virtual void b(); };
struct B : P0, P1 { char pad[0x2c]; B(void* x); virtual ~B(); };
struct SP { void* px; SP() : px(0) {} ~SP(); };
struct D : B { int n; SP s; D(void* x); virtual void a(); virtual void b(); };
D::D(void* x) : B(x), n(0) { if (gl) logf(gl, "HammerTool created: %p", this); }
