// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
extern unsigned char gl;
void logf(int lvl, const char* fmt, ...);
struct P0 { virtual void a(); };
struct P1 { virtual void b(); };
struct B : P0, P1 { char pad[0x2c]; B(void* x); virtual ~B(); };
struct D : B { bool p, q; D(void* x); virtual void a(); virtual void b(); };
D::D(void* x) : B(x) { p = false; q = false; if (gl) logf(gl, "ArrowTool created: %p", this); }
