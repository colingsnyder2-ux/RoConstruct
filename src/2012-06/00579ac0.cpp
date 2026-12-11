// from server: 100% by Xemicl
// roc-cl: 50727
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct T { char c[12]; };
struct In {};
struct M { void set(T*); int pad; };
struct Out { int a; M m; };
void __cdecl g(In*, T*);
int __cdecl h();
void __cdecl f(Out* out, In* in)
{
    T t;
    g(in, &t);
    out->a = h();
    out->m.set(&t);
}