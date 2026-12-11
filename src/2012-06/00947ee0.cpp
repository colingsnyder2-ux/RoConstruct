// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct __declspec(dllimport) String { String(); ~String(); char d[28]; };
extern unsigned char gflag;
void logf(int, const char *, void *);
struct P0 { virtual ~P0(); };
struct P1 { virtual ~P1(); };
struct B : P0, P1 { char pad[0x2c]; virtual ~B(); };
struct D : B { String s; ~D(); };
D::~D()
{
    if (gflag) logf(gflag, "GameTool destroyed: %p", this);
}
