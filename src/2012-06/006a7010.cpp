// from server: 100% by Xemicl
// roc-cl: 50727
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct __declspec(dllimport) String { String(const String&); ~String(); char d[28]; };
struct Cl { void (*fn)(int, int, String); String s; };
void f(Cl **pp, int a, int b)
{
    Cl *c = *pp;
    c->fn(a, b, c->s);
}
