// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct String; struct Opt;
extern void (__thiscall *destroyString)(String*);
extern void (__thiscall *destroyOpt)(Opt*);
struct String { int pad; char d[24]; ~String() { destroyString(this); } };
struct Raw { char d[28]; };
struct Opt { char d[12]; };
struct E { int p0; String a; Raw b; char p1[0x18]; bool has; char st[3]; Opt o; ~E() { if (has) { destroyOpt(&o); has = false; } destroyString((String*)&b); } };
void f(E* first, E* last) { for (; first != last; ++first) first->~E(); }
