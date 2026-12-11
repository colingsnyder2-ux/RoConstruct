// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct Sig { void notify(const void* g); };
extern char g1[];
struct C { char p[0x100]; bool v; char q[0x144-0x101]; Sig sig; void set(bool x); };
void C::set(bool x) { if (x != v) { v = x; sig.notify(g1); } }
