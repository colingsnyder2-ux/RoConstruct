// from server: 92% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct __declspec(dllimport) Str { const char* get(); };
struct __declspec(dllimport) BS { BS(const char*); ~BS(); char d[4]; };
extern Str gs;
extern const char iid[];
struct C { void err(void** p, const char* i, long hr, BS* b); void f(void** p); };
void C::f(void** p) { if (*p == 0) { BS b(gs.get()); err(p, iid, (long)0x80010402, &b); } }
