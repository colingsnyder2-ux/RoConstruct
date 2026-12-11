// from server: 78% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct __declspec(dllimport) String { String(const String&); ~String(); String& operator=(const String&); char d[28]; };
struct P { String s; int v; };
struct G { int f; G() : f(0) {} ~G() {} };
 P* f(P* p, String s, int v) { volatile int z = 0; p->s = s; z = 1; p->v = v; return p; }

