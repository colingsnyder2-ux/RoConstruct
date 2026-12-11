// from server: 100% by Xemicl
// roc-cl: 50727
// roc-flags: /O2 /GS- /EHsc /MD
struct __declspec(dllimport) Exc { Exc(); virtual ~Exc(); char d[8]; };
bool chk(void *, void *);
struct S { void *p; void f(void *a, int b); };
void S::f(void *a, int b){ if (!chk(p, a)) throw Exc(); }
